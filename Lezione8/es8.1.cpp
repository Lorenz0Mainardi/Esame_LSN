#include <iostream>
#include "metro.h"

using namespace std;

int main (){


    int N = 100000;
    double hbar = 1; double m = 1;
    int nblocks = 100 ; 
    int steps = N / nblocks ; 

    Metro vmc ;
    vmc.initialize() ;  //inizializzo il random 

    //Setto il punto di partenza
    double x_i = 0.5;
    vmc.setx(x_i) ; 
     
    //mu e sigma sono inizialmente fissati
    vmc._Eloc = 0. ;
    vmc._delta = 1 ; 
    vmc._sigma = 0.5 ; 
    vmc._mu = 1. ; 
        
    vector<double> av, av2;
    double sum1 = 0, sum2 = 0, sum3=0, E=0 ;
    vector<double> prog, prog2, errp ;  

    
    for(int i=0; i < nblocks; i++){ //loop sui blocchi
        
        vmc._Eloc = 0 ;

        for(int j=0; j < steps; j++){ //loop sugli steps in un blocco

            //faccio uno step dell'algoritmo di Metropolis
            vmc.step() ; 
            //Calcolo l'energia in quel punto
            vmc.measure();

        }
        //medie del singolo blocco
        av.push_back(vmc._Eloc/double(steps)) ; 
        av2.push_back(av[i]*av[i]);
    }
    
    //medie progressive totali
    for(int i=0; i < nblocks; i++){ 
        sum2 = 0;
        sum3 = 0;
        for(int j=0; j <=i; j++){ 
            sum2 += av[j];
            sum3 += av2[j];
        }
        sum2 /= (i+1.);
        sum3 /= (i+1.);
        prog.push_back(sum2);
        prog2.push_back(sum3);
        errp.push_back(vmc.error(sum2,sum3,i));

    }
    cout << "acceptance" << double(vmc._naccepted) / N  << " , delta =  " << vmc._delta ; 

    //carico i risultati su file
    ofstream file1("OUTPUT/ris8.1_mu1_sig05.dat");
    
    for(int i=0;i<nblocks; i++){
        file1 << i << " " << prog[i] << " " << errp[i] <<endl ; 
    }  
    file1.close();

    return 0;

}