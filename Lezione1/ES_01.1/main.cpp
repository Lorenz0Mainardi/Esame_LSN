
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"

using namespace std;

//Incertezza statistica tramite il metodo a blocchi
double error(double avg, double avg2, int n);
   
int main (){

   //Inizializzo il generatore di numeri casuali
   Random rnd;
   int seed[4];  //se voglio cambiare il seme va cambiato seed.in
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

   int M = 100000; //Numero totale di estrazionni
   int N = 100;  //Numero totale di blocchi
   int L = M/N;  //Lunghezza di ogni blocco
   double r= 0;
   
   
   double sum1_M =0., sum2_M =0, sum3_M= 0.;
   vector<double> av_M, av_M2 ; 
   vector<double> sum_prog_M, err_prog_M ;

   double sum1_V =0., sum2_V =0., sum3_V= 0.;
   vector<double> av_V, av_V2 ; 
   vector<double> sum_prog_V, err_prog_V ;
   
   for(int i=0; i<N; i++){
                
      for(int j=0; j<L; j++){

         r = rnd.Rannyu();
         sum1_M += r ;
         sum1_V += pow( (r- 0.5) , 2 ); 
      }  

      //Medie del blocco
      av_M.push_back(sum1_M/L); 
      av_M2.push_back(av_M[i]*av_M[i]);
      sum1_M = 0. ;

      av_V.push_back(sum1_V/L); 
      av_V2.push_back(av_V[i]*av_V[i]);
      sum1_V = 0. ;
   }

   //Calcolo delle medie progressive con errori
   for(int i=0; i<N; i++){
      sum2_M = 0;
      sum3_M = 0;
      sum2_V = 0;
      sum3_V = 0;
   
      for(int j=0; j<=i; j++){
         
         sum2_M += av_M[j];
         sum3_M += av_M2[j];

         sum2_V += av_V[j];
         sum3_V += av_V2[j];
      }

      sum2_M /= (i+1.);
      sum3_M /= (i+1.);

      sum2_V /= (i+1.);
      sum3_V /= (i+1.);

      sum_prog_M.push_back(sum2_M);
      err_prog_M.push_back(error(sum2_M, sum3_M, i)) ;

      sum_prog_V.push_back(sum2_V);
      err_prog_V.push_back(error(sum2_V, sum3_V, i)) ;


   }

   //File di output
   ofstream file1("risultati1.dat");
      ofstream file2("risultati2.dat");
   for(int i=0;i<N;i++){

      file1 << (i+1) << " " << sum_prog_M[i] << " " << err_prog_M[i] <<endl ;
      file2 << (i+1) << " " << sum_prog_V[i] << " " << err_prog_V[i] <<endl ;  
   }  
   file1.close();
   file2.close();

   //Calcolo del Chi2
   int n = 10000; //Numero di lanci per ogni test
   int m = 100;   //Numero di sottointervalli in cui divido [0,1]
   int blocchi = 100; //Numero di test (cosi ho una stima scorrelata di chi2)

   vector<double> chi2 ;
   double s = 0, chi = 0. ;
   int bin = 0;
   int E = n/m ; //Numero atteso di eventi per ciascun bin

   //Valor medio di chi2 con teo limite centrale e valori scorrelati
   for(int i=0; i<blocchi; i++){ 
      
      vector<int> cont(m,0);

      for(int j=0; j<n; j++){
         s = rnd.Rannyu() ;

         //scelgo il bin e aumento solo il suo contatore
         bin = int(s*m); 
         cont[bin]++ ;
      }

      chi = 0;  
      for(int j=0; j<m; j++){
         chi += pow(cont[j]-E, 2) / E ;
      }

      chi2.push_back(chi) ;
   
   }
   
   //FIle di output
   ofstream isto("dati_chi2.dat");
   for(int i=0;i<m;i++){
      isto << " " << chi2[i] << endl ;
   }

   isto.close();
   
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