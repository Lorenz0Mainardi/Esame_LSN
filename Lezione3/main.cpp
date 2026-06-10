
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <vector>
#include <cmath>

#include "random.h"


using namespace std;

//Incertezza statistica con data blocking
double error(double avg, double avg2, int n);

//Sampling diretto del prezzo finale dell'asset (per GMB(mu, sig^2))
double S_fin(double t, double S_i, double mu, double sig,double w);
   
int main (){

    //Inizializzazione del generatore
    Random rnd;
    int seed[4];
    int p1, p2;
    ifstream Primes("Primes");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
        Primes >> p1 >> p2 ; 
    } else cerr << "PROBLEM: Unable to open Primes" << endl;
    Primes.close();

    ifstream input("seed.in");
    string property;
    if (input.is_open()){
        while ( !input.eof() ){
            input >> property;
            if( property == "RANDOMSEED" ){
                input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
                rnd.SetRandom(seed,p1,p2);
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;


    //PARAMETRI 
    int M = 10000;  //numero totale di step
    int N = 100;    //numero di blochi
    int L = M/N;    //campionamenti per blocco

    double S_0 = 100;   //prezzo iniziale dell'asset
    double T = 1.;      //tempo finale
    double K = 100. ;   //strike price
    double r = 0.1 ;    //tasso d'interesse (risk-free)
    double vol = 0.25;  //volatilità

    double C_fin = 0, C_sim = 0, P_fin = 0, P_sim = 0; 
    double S_T = 0;
    double w = 0, z=0 ;

    //vettore per il campionamento discretizzato
    vector<double> S_disc(101);
    S_disc[0] = S_0;
 

    vector<double> av_Cfin, av2_Cfin ; 
    double sum1_Cfin= 0, sum2_Cfin = 0, sum3_Cfin = 0; 
    vector<double> sum_prog_Cfin,  err_prog_Cfin ;

    vector<double> av_Csim, av2_Csim ; 
    double sum1_Csim= 0, sum2_Csim = 0, sum3_Csim = 0; 
    vector<double> sum_prog_Csim, err_prog_Csim;

    vector<double> av_Pfin, av2_Pfin ; 
    double sum1_Pfin= 0, sum2_Pfin = 0, sum3_Pfin = 0; 
    vector<double> sum_prog_Pfin, err_prog_Pfin;

    vector<double> av_Psim, av2_Psim ; 
    double sum1_Psim= 0, sum2_Psim = 0, sum3_Psim = 0; 
    vector<double> sum_prog_Psim, err_prog_Psim;
 

    //simulazione MC
    for(int i=0; i<N; i++){

        for(int j=0; j<L;j++){

            //1) Sampling Diretto 
            w = rnd.Gauss(0,sqrt(T)) ; //Gauss vuole media e deviazione standard
            S_T = S_fin(T,S_0,r,vol,w) ;
            
            C_fin = exp(-r*T) * max(0., S_T - K);
            P_fin = exp(-r*T) * max(0., K - S_T);

            //2) Sampling discretizzato, 100 passi di dt = 0.01
            for(int k=0; k<100; k++){
                z = rnd.Gauss(0,1);
                S_disc[k+1] = S_disc[k] * exp((r-(vol*vol/2.))*(0.01) + vol*z*sqrt((0.01))) ;
                
            }
            C_sim = exp(-r*T) * max(0., S_disc[100] - K);
            P_sim = exp(-r*T) * max(0., K - S_disc[100]);
             
            sum1_Cfin  += C_fin ; 
            sum1_Csim += C_sim ;
            sum1_Pfin  += P_fin ;
            sum1_Psim += P_sim ; 
        }
        //accumulo le medie di blocco
        av_Cfin.push_back(sum1_Cfin/L);
        av2_Cfin.push_back(av_Cfin[i]*av_Cfin[i]);
        sum1_Cfin = 0. ;  

        av_Csim.push_back(sum1_Csim/L);
        av2_Csim.push_back(av_Csim[i]*av_Csim[i]);
        sum1_Csim = 0. ;  

        av_Pfin.push_back(sum1_Pfin/L);
        av2_Pfin.push_back(av_Pfin[i]*av_Pfin[i]);
        sum1_Pfin = 0. ;  

        av_Psim.push_back(sum1_Psim/L);
        av2_Psim.push_back(av_Psim[i]*av_Psim[i]);
        sum1_Psim = 0. ;

    }


    //medie e errori progressivi 
    for(int i=0; i<N; i++){
        sum2_Cfin= 0;
        sum3_Cfin= 0;

        sum2_Csim= 0;
        sum3_Csim= 0;

        sum2_Pfin= 0;
        sum3_Pfin= 0;

        sum2_Psim= 0;
        sum3_Psim= 0;

        for(int j=0; j<=i; j++){

            sum2_Cfin += av_Cfin[j];
            sum3_Cfin += av2_Cfin[j];

            sum2_Csim += av_Csim[j];
            sum3_Csim += av2_Csim[j];

            sum2_Pfin += av_Pfin[j];
            sum3_Pfin += av2_Pfin[j];

            sum2_Psim += av_Psim[j];
            sum3_Psim += av2_Psim[j];

        }
        sum2_Cfin /= (i+1.);
        sum3_Cfin /= (i+1.);
        sum_prog_Cfin.push_back(sum2_Cfin);
        err_prog_Cfin.push_back(error(sum2_Cfin, sum3_Cfin, i));

        sum2_Csim /= (i+1.);
        sum3_Csim /= (i+1.);
        sum_prog_Csim.push_back(sum2_Csim);
        err_prog_Csim.push_back(error(sum2_Csim, sum3_Csim, i));
    
        sum2_Pfin /= (i+1.);
        sum3_Pfin /= (i+1.);
        sum_prog_Pfin.push_back(sum2_Pfin);
        err_prog_Pfin.push_back(error(sum2_Pfin, sum3_Pfin, i));

        sum2_Psim /= (i+1.);
        sum3_Psim /= (i+1.);
        sum_prog_Psim.push_back(sum2_Psim);
        err_prog_Psim.push_back(error(sum2_Psim, sum3_Psim, i));
    
    }


    //Salvo i risultati su file
    ofstream file1("ris_Cdir.dat");
    ofstream file2("ris_Csim.dat");
    ofstream file3("ris_Pdir.dat");
    ofstream file4("ris_Psim.dat");

    for (int i = 0; i < N; i++) {

        file1 << (i+1) << " " << sum_prog_Cfin[i] << " " << err_prog_Cfin[i] << endl;
        file2 << (i+1) << " " << sum_prog_Csim[i] << " " << err_prog_Csim[i] << endl;
        file3 << (i+1) << " " << sum_prog_Pfin[i] << " " << err_prog_Pfin[i] << endl;
        file4 << (i+1) << " " << sum_prog_Psim[i] << " " << err_prog_Psim[i] << endl;
    }

    file1.close();
    file2.close();
    file3.close();
    file4.close();
       
    rnd.SaveSeed();
    return 0;
}



double error(double av_ung, double av_ung2, int n){
    if(n==0) {
        return 0;
    }
    else{
    return  sqrt((av_ung2 - av_ung*av_ung)/n);
    }
} 

double S_fin(double t,double S_i, double mu, double sig,double w){
    return S_i * exp((mu-sig*sig/2.)*t + sig*w);
}

