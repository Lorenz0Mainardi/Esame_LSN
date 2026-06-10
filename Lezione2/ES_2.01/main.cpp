
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"

using namespace std;

//Incertezza statistica tramite data blockign
double error(double avg, double avg2, int n);
   
int main (){

    //Inizializzo il generatore casuale
    Random rnd;
    int seed[4];
    int p1, p2;
    ifstream Primes("Primes");
    if (Primes.is_open()){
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


    int M = 100000; //Numero totale di lanci
    int N = 100;    //Numero di blocchi
    int L = M/N;    //Lanci per blocco

    //variabili metodo uniforme
    double f=0,r=0;
    vector<double> av_U, av2_U ;
    double sum1_U=0 , sum2_U=0, sum3_U=0 ; 
    vector<double> sum_prog_U,  err_prog_U ; 

    //variabili importance sampling
    double g=0,s=0,y=0;
    vector<double> av_IS, av_IS2 ;
    double sum1_IS=0, sum2_IS=0, sum3_IS= 0 ; 
    vector<double> sum_prog_IS,  err_prog_IS ; 
    
    for(int i=0; i<N; i++){

        for(int j=0; j<L; j++){

            //metodo uniforme
            r = rnd.Rannyu() ;
            f = (M_PI/2.)*cos(M_PI*r / 2) ;
            sum1_U += f ; 

            //importance sampling
            //nell'integrale : f(x)dx = [f(x)/p(x)]*(p(x)dx)
            //scelgo p(x) decrescente tra (0,1), p(x)=1-x e poi normalizzo p(x)=2(1-x)
            //la cumulativa e' F(x)= 2x-x^2 , risolvo l'eq -x^2 -2x + r = 0 --> x = 1 +- (1-r)^0,5
            //x = 1 - (1-r)^0.5 segue la p(x) , ho pres quella con il meno cosi x sta tra (0,1)
        
            s = rnd.Rannyu() ;
            y = 1. - sqrt(1.-s) ;
            g = ((M_PI/2.)*cos(M_PI*y /2.) ) / (2-2*y) ; //f(x)/p(x)
            sum1_IS += g ;

        }
        //Salvo le medie del blocco
        av_U.push_back(sum1_U/L);
        av2_U.push_back(av_U[i]*av_U[i]);
        sum1_U = 0. ;

        av_IS.push_back(sum1_IS/L);
        av_IS2.push_back(av_IS[i]*av_IS[i]);
        sum1_IS = 0. ;
    }

    //Data Blocking e scrittura su file
    ofstream file1("risultati2_1.dat");
    ofstream file2("risultati2_2.dat");
    
    for(int i=0; i<N; i++){
        sum2_U = 0;
        sum3_U = 0;

        sum2_IS = 0;
        sum3_IS = 0;

        for(int j=0; j<=i; j++){

            sum2_U += av_U[j];
            sum3_U += av2_U[j];

            sum2_IS += av_IS[j];
            sum3_IS += av_IS2[j];
        }
        sum2_U /= (i+1.);
        sum3_U /= (i+1.);
    
        sum_prog_U.push_back(sum2_U);
        err_prog_U.push_back(error(sum2_U, sum3_U, i));

        sum2_IS /= (i+1.);
        sum3_IS /= (i+1.);

        sum_prog_IS.push_back(sum2_IS);
        err_prog_IS.push_back(error(sum2_IS, sum3_IS, i));

        file1 << (i+1) << "   "  << sum_prog_U[i] << "   " << err_prog_U[i] <<endl ; 
        file2 << (i+1) << "   " << sum_prog_IS[i] << "   " << err_prog_IS[i] <<endl ; 
        //Salvo comunque i risultati in vector per eventuali controlli.
    }

    file1.close();
    file2.close();

    rnd.SaveSeed();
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