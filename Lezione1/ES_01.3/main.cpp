#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"


using namespace std;

//Incertezza statistica tramite il metodo a blocchi
double error(double avg, double avg2, int n);


int main(){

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


    int M = 50000; //Numero di lanci
    int N = 100;   //Numero di blocchi
    int L_block = M/N ; //Numero di tiri per blocco

    double L = 2. ; //Lunghezza ago
    double d = 5. ; //distanza tra le linee
    
    int n_hit = 0. ;
    double sin_theta=0., a=0., b=0., P=0., y=0.; 

    vector<double> pi_blok, avg, avg2, err_prog ; 
    double sum=0., sum2=0. ;

    //DATA BLOCKING
    for(int i=0; i<N; i++){
        n_hit = 0 ;

        for(int j=0; j<L_block; j++){

            //distanza dal centro dell'ago alla riga più vicina
            y = rnd.Rannyu()*(d/2.) ; 
            
            //Ricavo direttamente sintheta tra 0 e pi/2
            do{    
                a = rnd.Rannyu(0. , 1.);
                b = rnd.Rannyu(0. , 1.);
            }while(a*a+b*b > 1.);

            sin_theta = b / sqrt(a*a + b*b) ;

            //Intersezione con la riga
            if( y <= (L/2.)*sin_theta){
                n_hit++ ; 
            }
        }

        //Calcolo la probabilità 
        P = double(n_hit) / double(L_block) ;

        //Calcolo Pi dal blocco
        if(n_hit != 0){
        pi_blok.push_back((2.*L) / (P*d)) ;
        }
        else{
        pi_blok.push_back(0.) ; //evito di dividere per zero 
        }

    }
    
    //MEDIE PROGRESSIVE + CARICAMENTO SU FILE
    ofstream file1("risultati1.3.dat");
    for(int i=0; i<N; i++){
  
        sum = 0.;
        sum2 = 0.;

        for(int j=0; j<=i; j++){
            sum += pi_blok[j] ;
            sum2 +=(pi_blok[j]*pi_blok[j]) ;
        }

        avg.push_back(sum/(i+1.));
        avg2.push_back(sum2/(i+1.));
        err_prog.push_back(error(avg[i], avg2[i], i)) ; 

        file1 << (i+1) << "   " << avg[i] << "   " << err_prog[i] << endl ; 
    }
    file1.close();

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
