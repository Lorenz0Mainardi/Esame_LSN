#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

#include "random.h"
#include "random_walk.h"

using namespace std;

//Incertezza statistica con data blocking
double error(double avg, double avg2, int n);
   
int main (){

    int M = 10000;    //Numero di RW
    int N = 100;      //Numero di blocchi
    int L = M/N;     //RW per blocco
    int nstep = 100; //Numero massimo di passi

    //Creo i due RW
    RandomWalk rw_disc(true) ;
    RandomWalk rw_cont(false) ;

    //Accumulatori sui blocchi
    vector<double> sum_c(nstep, 0.) , su2_c(nstep, 0.), err_c(nstep, 0.) ;
    vector<double> sum_d(nstep, 0.) , su2_d(nstep, 0.), err_d(nstep, 0.) ;

    //Medie sul singolo blocco
    vector<double> block_avg_c(nstep, 0.) ; 
    vector<double> block_avg_d(nstep, 0.) ; 
    

    for(int i=0; i<N; i++){

        //Ripulisco ogni volta gli accumulatori
        fill(block_avg_d.begin(), block_avg_d.end(), 0.) ; 
        fill(block_avg_c.begin(), block_avg_c.end(), 0.) ; 

        //Genero L RW indipendenti
        for(int j = 0; j<L; j++){

            //Faccio ripartire i RW
            rw_cont.restart();
            rw_disc.restart();

            //Evolvo ongi volta il RW
            for(int k=0; k<nstep; k++){
 
                rw_disc.step() ;              
                rw_cont.step() ;

                //Accumulo r^2 per ogni passo k 
                block_avg_d[k] += rw_disc.length2() ;
                block_avg_c[k] += rw_cont.length2() ; 
                
            }
        }   

        //Medie di blocco e scrittura su file
        for(int k=0; k<nstep; k++){

            block_avg_c[k] /= double(L) ; //valori medi per un blocco
            sum_c[k] += block_avg_c[k] ;  //100 valori medi e li sommo per ogni blocco 
            su2_c[k] += (block_avg_c[k]*block_avg_c[k]) ;

            block_avg_d[k] /= double(L) ;  //valori medi per un blocco
            sum_d[k] += block_avg_d[k] ;  //100 valori medi e li sommo per ogni blocco 
            su2_d[k] += (block_avg_d[k]*block_avg_d[k]) ;
            
            //block_avg verrà ripristinato dopo ogni blocco, 
            //sum non viene ripristinato, ma salverà i valori dei successivi blocchi
        }
    }

    ofstream file1("rw_discreto.dat");
    ofstream file2("rw_continuo.dat");
    
    for(int k=0; k<nstep; k++){
        //divido per i blocchi per avere le medie finali, 100 valori in base allo step k dei rw. 
        double avg_c = sum_c[k] / N ; 
        double avg2_c = su2_c[k] / N ; 
        double err_c_r2 = error(avg_c, avg2_c, N) ; 

        double avg_d = sum_d[k] / N ; 
        double avg2_d = su2_d[k] / N ; 
        double err_d_r2 = error(avg_d, avg2_d, N) ; 

        //Calcolo ora la radice e l'errore con la propagazione degli errori, (ho errore di x ma voglio l'errore di sqrt(x))
        // G = sqrt(x) , err_G = (dG/dx)*err_x = err_x / 2sqrt(x) , con x che è <r^2> . 
        double G_c = sqrt(avg_c) ; 
        double G_d = sqrt(avg_d) ; 
        double err_G_c = err_c_r2 / (2. * G_c) ; 
        double err_G_d = err_d_r2 / (2. * G_d) ; 
    
        //qui con sqrt perche cosi salvo sqrt(<r^2>)
        file1 << k+1 << "   " << G_d << "   " << err_G_d <<endl ; 
        file2 << k+1 << "   " << G_c << "   " << err_G_c <<endl ; 
    }

    file1.close(); 
    file2.close();

    rw_disc.finalize(); //ho inizializzato un unico rnd, quindi i due sono uguali 
    
    return 0;

}


double error(double avg, double avg2, int n){
    if(n==0) {
        return 0;
    }
    else{
    return  sqrt((avg2 - avg*avg)/n);
    }
} 