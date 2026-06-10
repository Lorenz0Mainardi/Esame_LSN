
#ifndef __Random_Walk__
#define __Random_Walk__

#include<vector>
#include "random.h"

using namespace std;


class RandomWalk {

private:
    vector<double> posiz; //salvo poi x,y,z
    bool disc;      //disc = true uso lattice, false uso continuo 
    Random rnd ; //serve per poter usare rannyu nei metodi 

public:
    RandomWalk(bool disc); //costruttore 
    
    void step(); //faccio un passso di rw

    vector<double> getPosition() const ;
    void printPosition() const ;
    
    double length() const ; //restituisce r
    double length2() const ; //restituisce r^2
    
    void restart() ; 

    void finalize() ;  //solo per salvare il seed del rnd
};

#endif