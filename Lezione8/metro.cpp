
#include <cmath>
#include <cstdlib>
#include <string>
#include <fstream>
#include "metro.h"


using namespace std;

void Metro :: initialize(){

    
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
                _rnd.SetRandom(seed,p1,p2);
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

}

void Metro :: step(){
     //evolvo seguendo il metropolis
    double _xnew = _x + _rnd.Rannyu(-1, 1)*_delta ;
    double A = psi2(_xnew)/psi2(_x);

    if(_rnd.Rannyu() < A){
        _x = _xnew ;
        _naccepted ++ ;
    }


}

void Metro :: measure(){
    _Eloc += (pot(_x) + Tpsi_psi(_x)) ;
     
}

double Metro :: psi2(double x){
    return exp(-1*((x-_mu)*(x -_mu)) / (_sigma*_sigma)) +  exp(-1*((x + _mu)*(x + _mu)) / (_sigma*_sigma)) + 2*exp(-1*(x*x+_mu*_mu)/(_sigma*_sigma)) ; 

}

double Metro::Tpsi_psi(double x){

    double s2 = _sigma * _sigma;
    double s4 = s2 * s2;

    double a = exp(-((x - _mu)*(x - _mu))/(2*s2));
    double b = exp(-((x + _mu)*(x + _mu))/(2*s2));
    double psi = a + b;

    double a_pp = ((x - _mu)*(x - _mu)/s4 - 1.0/s2) * a;
    double b_pp = ((x + _mu)*(x + _mu)/s4 - 1.0/s2) * b;

    double psi_pp = a_pp + b_pp;
    return -0.5 * (psi_pp / psi);
}

double Metro :: pot(double x){
    return (x*x - 2.5)*x*x ;
}
 
double Metro :: error(double av, double av2, int n){
    if(n==0) {
        return 0.;
    }
    else{
    return  sqrt((av2 - av*av)/n);
    }
} 

void Metro :: setx(double x){
    _x = x ; 
}

double Metro :: getx(){
    return _x ; 
}
double Metro :: get_Eblock(){
    return _E ; 
}
double Metro :: get_Errblock(){
    return _err ; 
}

double Metro :: new_mu(double mu, double delta){
    return mu + _rnd.Rannyu(-1,1)*delta;
}
double Metro :: new_sig(double sig, double delta){
    return sig + _rnd.Rannyu(-1,1)*delta;
}

void Metro :: E_blk(double N, double Nblocks, bool file){
    
    ofstream file3("OUTPUT/psi2.dat");
    ofstream file2("OUTPUT/Emin.dat");

    if(file == 1){
        file2 << " #: blk " << setw(12) << "E_blk" << setw(12) << "Err_blk" << endl ;
        file3 << "#  x " << setw(12) << "psi2" << endl ; 
    }
    

    vector<double> av, av2;
    double sum1 = 0, sum2 = 0, sum3=0 ;
    vector<double> prog, errp ;  
    int steps = N / Nblocks ; 
    for(int i=0; i < Nblocks; i++){ //loop over blocks
        _Eloc = 0 ;
        for(int j=0; j < steps; j++){ //loop over steps in a block

            step() ; 
            measure();

            if(file == 1){//se è la simulaz migliore salvo su file e campiono la pdf
                file3 << _x << setw(12) << psi2(_x) << endl ;  
            }

        }
        //medie di blocco
        av.push_back(_Eloc/double(steps)) ; 
        av2.push_back(av[i]*av[i]);
    }
    
    //medie totali
    for(int i=0; i < Nblocks; i++){ 
        sum2 = 0;
        sum3 = 0;
        for(int j=0; j <=i; j++){ 
            sum2 += av[j];
            sum3 += av2[j];
        }
        sum2 /= (i+1.);
        sum3 /= (i+1.);
        prog.push_back(sum2);
        errp.push_back(error(sum2,sum3,i));
    }
    //aggiorno i valori con il valore finale post datablocking
    _E = prog[Nblocks-1] ;
    _err =  errp[Nblocks-1] ; 

    if(file == 1){  
        for(int i=0;i<Nblocks; i++){
            file2 << "  " <<i << setw(12) << prog[i] << setw(12) << errp[i] <<endl ; 
        }  
    }
    file2.close();
    file3.close() ;
}

double Metro :: Rand01(){
    return _rnd.Rannyu();
}

void Metro :: SaveBest(){
    ofstream file4("OUTPUT/best.dat") ; 
    file4 << "#  mu" << setw(12) << " sigma " << endl ; 
    file4 << "  " << _mu <<  setw(12) << _sigma << endl ; 

    _rnd.SaveSeed();
}