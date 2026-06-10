#ifndef __Metro__
#define __Metro__

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <stdlib.h> 
#include <armadillo>
#include <vector>
#include "random.h"

using namespace std;
using namespace arma;

class Metro {

    private:

        double _x ;     //per posizione attuale
        double _xnew ;  //salvo il valore delle nuove posizioni
        double _E ;     //salvo il valore dell'energia dopo il datablocking
        double _err ;   //salvo il valore dell'errore dopo il datablocking
       
        Random _rnd;          // Random number generator

    public:
        double _sigma;
        double _mu ;
        double _delta ;        // Limite perr gestire xnew
        int _naccepted;        // Number of accepted moves 
        double _Eloc ;         // Energia per ogni passo
        void initialize();     // Inizializzo il Random Gen
        void step() ;          // evolvo il sistema con Metropolis
        void measure() ;       // misura energia locale

        double psi2(double x);        //modulo quadro della densita di probabilità 
        double Tpsi_psi(double x);    //applico H alla psi
        double pot(double x);         //potenziale
        double error(double av, double av2, int n); //errore per datablocking
        void setx(double x);          //setta poszione
        double getx() ;               //resituisce posizione
        double new_mu(double mu, double delta); //nuova mu casuale
        double new_sig(double sig, double delta); //nuova sigma causale
        void E_blk(double N, double Nblocks, bool file); //data blocking con cui calcolo il <H>
        double get_Eblock();          //<H>
        double get_Errblock();        //errore di <H>
        double Rand01();              //#casuale tra [0,1)
        void SaveBest();              //salva i parametri migliori
};


#endif 