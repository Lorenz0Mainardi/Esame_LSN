#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"

using namespace std;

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


    double somma1 = 0., somma2 = 0., somma3 = 0.;
    double r = 0.,e = 0. ,l = 0.;
    
    //Numero di lanci per calcolare la media
    int n = 0; //numero di lanci 
    vector<int> N = {1,2,10,100} ;

    int m = 10000 ;  //numero di medie generte 

    for(int k=0; k<int(N.size()); k++){ 
    //int su N.size perche sono due int diversi, cosi rendo anche N.size un signed perche prima era unsigned
    
        n = N[k];

        //creo i file per le 3 distirbuz
        ofstream out_u("uniform_"+to_string(n)+".dat"); 
        ofstream out_e("exp_"+to_string(n)+".dat");
        ofstream out_l("lorentz_"+to_string(n)+".dat");

        //in base agli n salvo le medie e poi le mando sui file, per m volte
        for(int j=0; j<m; j++){
        
            somma1 = 0;
            somma2 = 0;
            somma3 = 0;
        
            for(int i=0; i<n; i++){
                r = int(rnd.Rannyu(1, 7));
                e = rnd.Exp(1) ;
                l = rnd.Lorentz(0, 1); 
                somma1 += r;
                somma2 += e;  
                somma3 += l;
            }
        
            //carico direttamente su file cosi da non dover creare vector
            out_u << somma1/n <<endl ; 
            out_e << somma2/n <<endl ; 
            out_l << somma3/n <<endl ; 
        }
        //chiudo i file per poi riaprirli quando cambia n
        out_u.close();
        out_e.close();
        out_l.close();
    }
    //ho creato 12 file, 4(per le N) per ogni distribuzione 
    
    rnd.SaveSeed(); 

    return 0;

}

