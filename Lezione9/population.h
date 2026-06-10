#ifndef __population__
#define __population__

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <armadillo>
#include <stdlib.h> 
#include <vector>
#include "random.h"

using namespace std;
using namespace arma;

class Population {

private:

    mat _cit;    // N x 2 matrice di double, per coordinate x,y per ogni riga(path)
    imat _pop;   // M x N matrice di int, solo di indici
    vec _len;    // M  vettore di double con le lunghezze per ogni path

    int _M;  //numero individui
    int _N;  //numero popolazioni

    Random _rnd ; //generatore di numeri casuali

    //probabilità con cui avvengono mutazioni e crossover
    double _p_pair  = 0.10;
    double _p_shift = 0.15;
    double _p_block = 0.10;
    double _p_inv   = 0.35;
    double _p_cross = 0.55;

public:
    void Initialize(int M, int N);  //inizializza rnd 

    void Circle_city(double R);     //crea città lungo il cerchio
    void Square_city(double L);     //crea città dentro il quadrato
    void Random_pop();              //crea popolazione casuale

    double L1_ind(irowvec v1) const;//lunghezza dei path
    bool Check_ind(irowvec v1);     //check sugli individui

    void Sort_pop();                //riordina in base alla L1

    void Print_pop();               //stampa ogni path attuale                         
    void Print_city();              //stampo x, y di ogni città
    void Print_ind(irowvec v1);     //stampa singolo vettore
    void Print_len();               //stampa _len attuale
    
    int Selection();                //seleziona indice di un individuo
    void Mutation(irowvec& v1);     //applica le 4 mutazioni a un individuo
    void PairPerm(irowvec& v1);     //scambia due città
    void Shift(irowvec& v1);        //sposta m città di n posizioni
    void BlockPerm(irowvec& v1);    //scambia due blocchi uguali
    void Inversion(irowvec& v1);    //inverte l'ordine di un blocco

    void Crossover(const irowvec &p1, const irowvec &p2, irowvec &son1, irowvec &son2); //crossovr creando due nuovi figli
    irowvec Get_ind(int i);         //seleziona riga di pop
    void Set_pop(const imat& newpop);//sovrascrive _pop

    void Save_stas(int gen);         //salva L1 e HalfMean()
    double HalfMean() const ;        //media su M/2 di _len   
    void Save_path();                //salva le città in ordine come il best path 
    
};







#endif