
#include <iostream>
#include <fstream>
#include <string>
#include "metro.h"

using namespace std;

int main (int argc, char* argv[]){

    //data blocking 
    int N = 100000;
    int nblocks = 100 ; 
    int steps = N / nblocks ;
    
    double hbar = 1; 
    double m = 1;
    int nacc = 0 ; 
    int ntot = 0 ;

    Metro vmc ;
    //inizializzo il random gen
    vmc.initialize() ; 
    //setto posizione iniziale
    double x_i = 0.5;
    vmc.setx(x_i) ; 

    //variabili per calcolare la prima energia
    vmc._Eloc = 0. ;
    vmc._delta = 1 ; 
    vmc._sigma = 0.5 ; 
    vmc._mu = 1. ; 

    //variabili per il SA
    double T = 1.0 ; 
    double Tmin = 1e-3 ; 
    double alpha = 0.99 ;
    double mu_new = 0. ; 
    double sigma_new = 0. ;  
    
    double mu = 0 ;
    double sigma = 0 ; 

    //calcolo tramite data blocking un primo valor medio di H con mu e sigma fissati
    vmc.E_blk(N,nblocks, 0);
    double E_old = vmc.get_Eblock() ; 
    double err_old = vmc.get_Errblock() ;

    double old_mu = 0. ;
    double old_sigma = 0. ; 

 
    //apro il file in cui salvo i dati
    ofstream file1 ;
    file1.open("OUTPUT/H_of_T.dat") ; 
    file1 << "# T         E        err      mu       sigma  " << endl ; 

    //Simulated annealing
    while(T > Tmin){

        //salvo i vecchi valori di mu e sigma
        old_mu = vmc._mu ; 
        old_sigma = vmc._sigma ; 
        
        //creo i nuovi valori di mu e sigma e li assegno ai datamembri
        do{//delta = 0.1 per entrambi cosi ha 50% di acceptance
        mu_new = vmc.new_mu(vmc._mu, 0.1) ; 
        sigma_new = vmc.new_sig(vmc._sigma, 0.1) ; 
        }while(sigma_new <= 0  || mu_new <= 0); //esce solo quando entrambi sono positivi.
        vmc._mu = mu_new ;
        vmc._sigma = sigma_new;
    
        //nuovo datablocking con i nuovi parametri
        vmc.E_blk(N,nblocks, 0);
        double E_new = vmc.get_Eblock() ; 
        double err_new = vmc.get_Errblock();
        
        double deltaE = E_new - E_old ; 

        //Metropolis, accetto solo le condizioni che minimizzano E 
        if(deltaE < 0 || vmc.Rand01() < exp(-deltaE/T)){
            nacc ++; //mossa accettata
            //aggiorno i nuovi valori
            E_old = E_new ;  
            err_old = err_new   ;
        }
        else{
            //mossa rifiutata , ripristino i vecchi parametri
            vmc._mu = old_mu;
            vmc._sigma = old_sigma;
        }

        //diminusico la temperatura
        T *= alpha ; 
        ntot ++ ; 
        
        //stampo su file
        file1 << T << setw(12) << E_old << setw(12) << err_old << setw(12) << mu_new << setw(12) << sigma_new << endl   ;         
    }
    
    //riporto la posizione alla condizione iniziale e calcolo l'energia con i parametri minimizzati
    vmc.setx(x_i) ; 

    //salvo i parametri migliori e l'accettanza
    vmc.SaveBest() ; 

    //ultimo datablockign con i parametri minimizati
    vmc.E_blk(N, nblocks, 1); //bool = True cosi stampa su file
    
    //per verificare che acceptance sia circa il 50%
    cout << "ACCEPTANCE = " << double(nacc) / ntot ; 

    file1.close() ; 
    return 0;

}
