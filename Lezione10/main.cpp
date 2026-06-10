#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>

#include <armadillo>

#include "random.h"
#include "population.h"
#include "mpi.h"

using namespace std;
using namespace arma;

int main(int argc, char* argv[]) {

    //Inizializzo libreria MPI
    MPI_Init(&argc, &argv);

    int rank; //identificatore del processo
    int size; //numero totale di processi

    //salvo size e rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    //variabili per 
    MPI_Status stat_r , stat_s ; //per info sul messaggio 
    MPI_Request req_r , req_s ;  //per gestire le operazioni non bloccanti

    int itag = 1;                //tag dei messaggi

    //richiedo l'utilizzo di 11 processori
    if(size != 11){
        if(rank == 0)
            cerr << "Servono 11 processi !" << endl;

        MPI_Finalize();
        return 1;
    }

    
    int N = 110; //numero di città
    int M = 800; //individui per popolazione
    int n_gen  = 2500; //numero di generazioni
    int N_migr = 50;   //ogni quanti i singoli processi si scambiano gli individui 

    //inzializzo (per ogni rank) random generator, città e popolazione 
    Population pop;
    pop.Initialize_MPI(M, N, rank);
    pop.Read_cit("cap_prov_ita.dat") ;

    //randomizo i path
    pop.Random_pop();

    //verifico che i path delle popolazioni dopo essere stati mescolati non diano problemi
    for(int i = 0; i < M; i++){
        if(pop.Check_ind(pop.Get_ind(i)) == 0){
            cout << "Problema nel path " << i+1 << endl;
        }
    }
    //ordino la popolazione in base alla L minore
    pop.Sort_pop();

    vector<double> L1_gen(n_gen);
    vector<double> Lhalf_gen(n_gen);

    //ciclo sulle generazione
    for(int gen = 0; gen < n_gen; gen++){

        //matrice per una nuova popolazione
        imat newpop(M, N);

        for(int i = 0; i < M/2; i++){
            
            // selezione genitori
            int a = pop.Selection();
            int b = pop.Selection();

            //figli
            irowvec son1, son2;

            pop.Crossover(pop.Get_ind(a),pop.Get_ind(b),son1,son2);
            pop.Mutation(son1);
            pop.Mutation(son2);

             // salvo nella nuova popolazione
            newpop.row(2*i)   = son1;
            newpop.row(2*i+1) = son2;
        }

        //salvo la nuova generazione nella precedente
        pop.Set_pop(newpop);
        pop.Sort_pop();

        if((gen+1) % N_migr == 0){//da togliere nella seconda parte per 11 GA indipendenti////////////////////////////////////////////

            //ogni rank salva il suo miglior individuo
            irowvec best = pop.Get_ind(0);

            vector<int> finish(size);
            vector<int> start(size);

            //rank 0 salva vettore di 11 interi disordinati
            if(rank == 0){
                for(int i = 0; i < size; i++)
                    finish[i] = i;
                random_shuffle(finish.begin(), finish.end());
            }
            //mando l'array a tutti i rank
            MPI_Bcast(&finish[0],size,MPI_INT,0,MPI_COMM_WORLD);

            //creo vettore di partenze dove ogni posizione corrisponde a un rank che avra un rank in start da cui riceve e uno in finish a cui manda
            //per creare permutazione considero il primo valore di finish , start avrà uno zero in quella posizione.
            //poi per il secondo valore di finish , start avrà un uno in tale posizione etc.
            //cosi alla fine ogni rank ha un valore a cui mandare e uno da cui riceve che non si sovrappongono e mantengono la casualità
            for(int i = 0; i < size; i++) start[finish[i]] = i;

            vector<int> v_send(N);
            vector<int> v_recv(N);

            //trasformo in vector per sfruttare il riferimento
            for(int i = 0; i < N; i++) v_send[i] = best(i);

            //MPI_Sendrecv(&v_send[0],N,MPI_INT,dest,itag,&v_recv[0],N,MPI_INT,src,itag,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
            
            //ogni rank si appresta a ricevere e invia il suo migliore a un altro rank
            MPI_Irecv(&v_recv[0], N, MPI_INT, start[rank], itag, MPI_COMM_WORLD, &req_r); 
            MPI_Isend(&v_send[0], N, MPI_INT, finish[rank], itag, MPI_COMM_WORLD, &req_s); 
            //aspetto che sia la richiesta che l'invio del rank siano stati completati
            MPI_Wait(&req_r, &stat_r); 
            MPI_Wait(&req_s, &stat_s);
            

            irowvec temp(N);

            //riporto i migliori degli altri rank in irowvec
            for(int i = 0; i < N; i++) temp(i) = v_recv[i];

            //sostituiscono il peggiore individuo con quello appena ricevuto e riordinano
            pop.Set_ind(M-1, temp);
            pop.Sort_pop();

        }//////////////////////////////////////////////////////////////////////////////////////////////////////////////7

        //verifico sia ok per tutti gli individui
        for(int i = 0; i < M; i++){
            if(pop.Check_ind(pop.Get_ind(i)) == 0){
                cout << "Problema nel path "
                     << i+1
                     << endl;
            }
        }

        //per ogni generazione salvo L1 e la media
        L1_gen[gen] = pop.L1_ind(pop.Get_ind(0)) ;
        Lhalf_gen[gen] = pop.HalfMean() ; 

    }

    //ogni rank prende la L1 del suo miglior path
    double best_L = L1_gen[n_gen-1];
    vector<double> lung(size);
    //ogni rank manda tale L! al rank zero
    MPI_Gather(&best_L, 1, MPI_DOUBLE, &lung[0], 1, MPI_DOUBLE, 0, MPI_COMM_WORLD );

    int best_rank = 0 ;
    //il rank zero valuta il miglior rank in base a chi ha il path minore
    if(rank == 0 ){
        for(int i=0; i<size; i++){
            if(lung[i] < lung[best_rank]) best_rank = i ; 

        }
    }
  
    //il miglior rank viene aggiornato da zero a tutti gli altri
    MPI_Bcast(&best_rank,1,MPI_INT,0,MPI_COMM_WORLD);
    
    //il rank che ora sa di essere il migliore salva le sue statistiche
    if(rank==best_rank){ 
        pop.Save_path();
        pop.Save_stats_MPI(L1_gen, Lhalf_gen);
    }

    MPI_Finalize();

    return 0;
}