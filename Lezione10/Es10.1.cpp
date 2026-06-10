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

    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status stat_r , stat_s ; 
    MPI_Request req_r , req_s ; 

    int itag = 1;

    if(size != 11){
        if(rank == 0)
            cerr << "Servono 11 processi !" << endl;

        MPI_Finalize();
        return 1;
    }

    int N = 34;
    int M = 200;

    Population pop;
    pop.Initialize_MPI(M, N, rank);

    pop.Square_city(5.0);
    pop.Random_pop();

    for(int i = 0; i < M; i++){
        if(pop.Check_ind(pop.Get_ind(i)) == 0){
            cout << "Problema nel path " << i+1 << endl;
        }
    }

    pop.Sort_pop();

    int n_gen  = 1000;
    int N_migr = 50;

    for(int gen = 0; gen < n_gen; gen++){

        imat newpop(M, N);

        for(int i = 0; i < M/2; i++){

            int a = pop.Selection();
            int b = pop.Selection();

            irowvec son1, son2;

            pop.Crossover(
                pop.Get_ind(a),
                pop.Get_ind(b),
                son1,
                son2
            );

            pop.Mutation(son1);
            pop.Mutation(son2);

            newpop.row(2*i)   = son1;
            newpop.row(2*i+1) = son2;
        }

        pop.Set_pop(newpop);
        pop.Sort_pop();

        if((gen+1) % N_migr == 0){

            irowvec best = pop.Get_ind(0);

            vector<int> finish(size);
            vector<int> start(size);

            if(rank == 0){
                for(int i = 0; i < size; i++)
                    finish[i] = i;
                random_shuffle(finish.begin(), finish.end());
            }

            MPI_Bcast(&finish[0],size,MPI_INT,0,MPI_COMM_WORLD);

            for(int i = 0; i < size; i++) start[finish[i]] = i;

            vector<int> v_send(N);
            vector<int> v_recv(N);

            for(int i = 0; i < N; i++) v_send[i] = best(i);

            //MPI_Sendrecv(&v_send[0],N,MPI_INT,dest,itag,&v_recv[0],N,MPI_INT,src,itag,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
            
            MPI_Irecv(&v_recv[0], N, MPI_INT, start[rank], itag, MPI_COMM_WORLD, &req_r); 
            MPI_Isend(&v_send[0], N, MPI_INT, finish[rank], itag, MPI_COMM_WORLD, &req_s); 
            MPI_Wait(&req_r, &stat_r); 
            MPI_Wait(&req_s, &stat_s);

            irowvec temp(N);

            for(int i = 0; i < N; i++) temp(i) = v_recv[i];

            pop.Set_ind(M-1, temp);
            pop.Sort_pop();
        }


        for(int i = 0; i < M; i++){
            if(pop.Check_ind(pop.Get_ind(i)) == 0){
                cout << "Problema nel path "
                     << i+1
                     << endl;
            }
        }

        //pop.Save_stats(gen);
    }

    //pop.Save_path();

    MPI_Finalize();

    return 0;
}