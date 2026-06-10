#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <stdlib.h> 
#include <armadillo>
#include <vector>
#include "random.h"
#include "population.h"
 
using namespace std;
using namespace arma;



int main(int argc, char* argv[]) {

    if(argc != 3){
        cout << "Usage: " << argv[0] << " <N_cities> <M_individuals>" << endl;
        return 1;
    }

    int N = atoi(argv[1]);//numero di città
    int M = atoi(argv[2]);//individui per popolazione
    
    //inzializzo random generator, città e popolazione 
    Population pop ;
    pop.Initialize(M,N) ; 
    
    //pop.Square_city(5.0);
    pop.Circle_city(1.0);

    //randomizo i path
    pop.Random_pop();

    //verifico che i path delle popolazioni dopo essere stati mescolati non diano problemi
    for(int i=0; i<M; i++){
        if(pop.Check_ind(pop.Get_ind(i)) == 0){
            cout << "Problema nel path " << i+1 << endl ;
        }
    }
    //ordino la popolazione in base alla L minore
    pop.Sort_pop();

    //ciclo sulle generazione
    int n_gen = 100 ;  
    for(int gen=0; gen<n_gen; gen++){

        //matrice per una nuova popolazione
        imat newpop(M,N);

        for(int i=0; i<M/2; i++){

            // selezione genitori
            int a = pop.Selection();
            int b = pop.Selection();

            // figli
            irowvec son1, son2;

            pop.Crossover( pop.Get_ind(a),pop.Get_ind(b),son1,son2);
            pop.Mutation(son1);
            pop.Mutation(son2);

            // salvo nella nuova popolazione
            newpop.row(2*i)   = son1;
            newpop.row(2*i+1) = son2;
        }

        //salvo la nuova generazione nella precedente
        pop.Set_pop(newpop);
        pop.Sort_pop();
        //verifico sia ok tutti gli individui
        for(int i=0; i<M; i++){
            if(pop.Check_ind(pop.Get_ind(i)) == 0){
                cout << "Problema nel path " << i+1 << endl ;
            }
        }
        //salvo le caratteristiche della nuova popolazione
        pop.Save_stas(gen) ; 

    }
    //salvo la città e il path migliore
    pop.Print_city();
    pop.Save_path();
       
    return 0;
}

