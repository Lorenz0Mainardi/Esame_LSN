#include "random_walk.h"
#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;


RandomWalk :: RandomWalk(bool discreto) : posiz(3, 0.), disc(discreto) {

    //Inizializzo generatore di numeri casuali 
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

}
    
void RandomWalk :: step() {//step accetta 2 numero casuale tra zero e uno, nel caso discreto ne usa solo uno, nel caso continuo li usa entrambi

    if(disc){ //faccio un passo nel discreto (nell'if sto sott'intendendo disc == true)
        
        int direz = int(rnd.Rannyu()*6); //scelgo uno dei sei casi possibili
        if(direz == 0) posiz[0] += 1. ;
        if(direz == 1) posiz[0] -= 1. ;
        if(direz == 2) posiz[1] += 1. ;
        if(direz == 3) posiz[1] -= 1. ;
        if(direz == 4) posiz[2] += 1. ;
        if(direz == 5) posiz[2] -= 1. ;
    }

    else { //faccio un passo nel continuo, in una direzione uniforme in tutto lo spazio
        double r = rnd.Rannyu() ; 
        double theta = acos(1. - (2.*r )) ; 
        double phi = 2* M_PI * rnd.Rannyu();
        double a = 1. ;

        posiz[0] += a*sin(theta)*cos(phi) ;
        posiz[1] += a*sin(theta)*sin(phi) ;
        posiz[2] += a*cos(theta) ; 
    }
}

vector<double> RandomWalk :: getPosition() const {return posiz ;}

void RandomWalk ::printPosition() const {
    cout << "(" << posiz[0] << "," << posiz[1] << "," << posiz[2] << ")" << endl ;
}

double RandomWalk :: length() const {
    return sqrt((posiz[0]*posiz[0]) + (posiz[1]*posiz[1]) + (posiz[2]*posiz[2])); 
}

double RandomWalk::length2() const {
    return posiz[0]*posiz[0] + posiz[1]*posiz[1]+ posiz[2]*posiz[2];
}

void RandomWalk :: restart() { posiz[0] = posiz[1] = posiz[2] = 0. ; }

void RandomWalk :: finalize(){
    rnd.SaveSeed();
}

