#include <cmath>
#include <cstdlib>
#include <string>
#include <fstream>
#include "population.h"


using namespace std;
using namespace arma;

void Population::Initialize_MPI(int M,int N, int rank){

    //assegno M e N per creare la popolazione
    _M = M ; 
    _N = N ;
    //prima inizializzo random gen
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
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

    //SE PARALLELO ///////////////////////////////////////////////////////////////
    //ogni rank ha una diversa inizializzazione del random gen, cosi da essere indipendeti
    seed[0] += rank*100;
    seed[1] += rank*200;
    seed[2] += rank*300;
    seed[3] += rank*400;

    _rnd.SetRandom(seed,p1,p2);
    /////////////////////////////////////////////////////////////////////////////7
    
    ofstream coutf;
    coutf.open("OUTPUT/output.dat");
    coutf << "#   GEN:   FIRST_L1:   HALF_AVE_L1:  " << endl ;
    coutf.close() ;
  
    ofstream couts;
    couts.open("OUTPUT/best_path.dat");
    couts << "#  X:   Y:  " << endl ;
    couts.close();
}

void Population::Initialize(int M,int N){
    //assegno M e N per creare la popolazione
    _M = M ; 
    _N = N ;
    //prima inizializzo random gen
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
    
    ofstream coutf;
    coutf.open("OUTPUT/output.dat");
    coutf << "#   GEN:   FIRST_L1:   HALF_AVE_L1:  " << endl ;
    coutf.close() ;
  
    ofstream couts;
    couts.open("OUTPUT/best_path.dat");
    couts << "#  X:   Y:  " << endl ;
    couts.close();
}


void Population::Random_pop(){
    
    //DEVO AVER GIA' CREATO LE CITTA' PRIMA DI CHIAMARLO(già qua uso L1)
    _pop.set_size(_M,_N); // mat MxN
    _len.set_size(_M);    //vett N
    irowvec base = regspace<irowvec>(0,_N-1); //creo vett di 34 elementi in ordine

    for(int i=0; i<_M; i++) {
        irowvec path = base;
        //modifico dal secondo elemento in poi: per ogni riga mischio le colonne
        path.cols(1,_N-1) = shuffle(path.cols(1,_N-1));
        _pop.row(i) = path;
        _len(i) = L1_ind(Get_ind(i)); //riempo il vettore con le lunghezze per ogni path (gia con indici cambiati)
    }
    
}

void Population::Read_cit(const string& filename) {

    //apre il file
    ifstream input(filename);

    if(!input){
        cerr << "Errore apertura file " << filename << endl;
        exit(EXIT_FAILURE);
    }

    vector<double> x;
    vector<double> y;

    double x_temp, y_temp;

    //salva vettore di X e Y
    while(input >> x_temp >> y_temp){
        x.push_back(x_temp);
        y.push_back(y_temp);
    }

    //crea città di tale lunghezza e assegna x e y
    int N = x.size();
    _cit.set_size(N, 2);

    for(int i = 0; i < N; i++){
        _cit(i,0) = x[i];
        _cit(i,1) = y[i];
    }

    input.close();
}

void Population::Circle_city(double R) {

    _cit.set_size(_N, 2);

    for(int i = 0; i < _N; i++) {

        double theta = _rnd.Rannyu(0., 2. * M_PI);

        _cit(i,0) = R * cos(theta);
        _cit(i,1) = R * sin(theta);
    }
}

void Population::Square_city(double L ) {

    _cit.set_size(_N, 2);

    for(int i = 0; i < _N; i++) {

        _cit(i,0) = _rnd.Rannyu(-L, L);
        _cit(i,1) = _rnd.Rannyu(-L, L);
    }
    
}

irowvec Population::Get_ind(int i){
    return _pop.row(i);
}

bool Population::Check_ind(irowvec v1){//se true algoritmo corretto
    
    irowvec path = v1 ; 
    // vincolo: prima città sempre 0
    if(path(0) != 0)
        return false;

    // deve contenere tutte le città una sola volta
    if((sum(path)) != ((_N-1)*(_N)/2)) {
        return false;
    }

    return true;
}


double Population::L1_ind(irowvec v1) const {

    irowvec path = v1 ; 

    double L = 0.;

    // somma lungo il percorso
    for(int j = 0; j < _N - 1; j++) {

        int a = path(j);
        int b = path(j + 1);

        //calcolo L1 per tutte le città
        double dx = _cit(a,0) - _cit(b,0);
        double dy = _cit(a,1) - _cit(b,1);

        L += sqrt(dx*dx + dy*dy);
    }
    // ritorno all'origine per calcolare l'ultima lunghezza
    int last  = path(_N - 1);
    int first = path(0);

    double dx = _cit(last,0) - _cit(first,0);
    double dy = _cit(last,1) - _cit(first,1);

    L += sqrt(dx*dx + dy*dy);

    return L;
}

void Population::Sort_pop(){


    uvec idx = sort_index(_len); 
    //mi da vettore di unsigned che hanno valori in base a un eventuale ordinamento per L crescente  

    imat new_pop = _pop.rows(idx); //_pop si riordina in base all'ordine in cui gli passo gli indici
    vec new_len   = _len(idx);  //stessa cosa per il vettore

    //assegno i nuovi valori ordinati
    _pop = new_pop;
    _len = new_len;

}


void Population::Print_pop(){
    for(int i=0; i<_M; i++){
        cout << "path numero " << i+1 << " : " << _pop.row(i) << endl ;
    }
}

void Population::Print_city(){
    for(int i=0; i<_N; i++){
        cout << "città numero " << i+1 << " , (x,y) =  ( " << _cit(i,0) << " , " << _cit(i,1) << " )" << endl ;
    }
}

void Population::Print_ind(irowvec v1){

    cout << "size = " << v1.n_elem  << endl ; 
    for(int i=0; i<v1.n_elem; i++){
        cout << "componente" << i << " = " << v1(i) << endl ;
    }
}

void Population::Print_len(){
    for(int i=0;i<_M;i++){
        cout << "L1 del path " << i+1 << " : " << _len(i) << endl  ; 
    }
}

int Population::Selection() {

    double r = _rnd.Rannyu();
    double p = 3.0;//p > 1 , cosi sono favoriti gli indici piccoli, dove L1 sarà minore
    int j = int(_M * pow(r,p));

    return j;
}

void Population::Mutation(irowvec& v1){
  //in base a ogni probabilità applico le mutazioni, indipendenti tra loro
    if(_rnd.Rannyu() < _p_pair){
       PairPerm(v1);
    }

    if(_rnd.Rannyu() < _p_shift){
        Shift(v1);
    }
    if(_rnd.Rannyu() < _p_block){
       BlockPerm(v1);
    }
    if(_rnd.Rannyu() < _p_inv){
        Inversion(v1);
    }
}

void Population::PairPerm(irowvec& v1){
    
    irowvec path = v1 ; 
    irowvec backup = v1 ; 

    //scelgo due indici casuali escludendo la prima città
    int a = int(_rnd.Rannyu(1,_N));
    int b = int(_rnd.Rannyu(1,_N));
    
    //scambio le due città
    int temp = path(b);
    path(b) = path(a);
    path(a) = temp ; 

    v1 = path ; 
    if(Check_ind(v1) == 0){
        cerr << "PairPerm di inviduo non valida, riprisino" << endl ;
        v1 = backup ;
    }
}

void Population::Shift(irowvec& v1) {

    irowvec path = v1;
    irowvec backup = v1 ;

    int m = int(_rnd.Rannyu(1, _N-2));      //lunghezza blocco da traslare
    int mi = int(_rnd.Rannyu(1, _N - m));   //inizio del blocco
    int end = mi + m - 1;                   //fine del blocco
    int n = int(_rnd.Rannyu(1, _N - end));  //numeri di posizioni nella traslazione

    irowvec temp1 = path.cols(mi, end);     //salvo il blocco da traslare
    irowvec temp2 = path.cols(end + 1, end + n); //salvo il blocco che andrà a sx
    path.cols(mi, mi + n - 1) = temp2;      //shift a sx di temp2
    path.cols(mi + n, mi + n + m - 1) = temp1;//inserisco il blocco traslato
    
    v1 = path;
        if(Check_ind(v1) == 0){
        cerr << "Shift di inviduo non valido, ripristino" << endl ;
        v1 = backup ;
    }

}

void Population::BlockPerm(irowvec& v1) {

    irowvec path = v1;
    irowvec backup = v1 ;

    int m = int(_rnd.Rannyu(1, _N/2));              //lunghezza dei 2 blocchi
    int mi1 = int(_rnd.Rannyu(1, _N - 2*m + 1));    //inizio primo blocco (cosi al min parto da 1, fino a N-2)
    int mi2 = int(_rnd.Rannyu(mi1 + m, _N - m + 1));//inizio secondo blocco(cosi al 'min' di m1 parto da N/2+1, al 'max' di m1 parto da N-1)
    int end1 = mi1 + m - 1;
    int end2 = mi2 + m - 1;

    //salvo i due blocchi
    irowvec temp1 = path.cols(mi1, end1); 
    irowvec temp2 = path.cols(mi2, end2);
    //scambio i due blocchi
    path.cols(mi1, end1) = temp2; 
    path.cols(mi2, end2) = temp1;

    v1 = path;
    if(Check_ind(v1) == 0){
        cerr << "BlockPerm di inviduo non valida, ripristino" << endl ;
        v1 = backup ; 
    }
}

void Population::Inversion(irowvec& v1){
    
    irowvec path = v1;
    irowvec backup = v1 ;

    int m = int(_rnd.Rannyu(1,_N));             //lunghezza del blocco da invertire
    int mi = int(_rnd.Rannyu(1, _N-m +1)) ;     //inizio del blocco
    //inverto l'ordine delle città nel blocco
    irowvec temp = path.cols(mi, mi+m-1);
    path.cols(mi, mi+m-1) = reverse(temp) ; 
    
    v1 = path ;
    if(Check_ind(v1) == 0){
        cerr << "Inversion di inviduo non valida , ripristino" << endl ;
        v1 = backup ; 
    }
}

void Population::Crossover(const irowvec &p1, const irowvec &p2, irowvec &son1, irowvec &son2){
     //tengo costante i genitori e modifico solo i 2 figli
    if(_rnd.Rannyu() < _p_cross){
       
        son1.set_size(_N);
        son1.fill(0);
        son2.set_size(_N);
        son2.fill(0);

        int a = int(_rnd.Rannyu(2,_N-1)) ;      //punto casuale in cui taglio

        //prima del taglio i figli rimangono uguali al rispettivo genitore
        son1.cols(0,a-1) = p1.cols(0,a-1);
        son2.cols(0,a-1) = p2.cols(0,a-1);
        
        //dopo il taglio riempo con le città dell'altro genitore
        //nell' ordine in cui compaioni, saltando quelle già presenti
        int k = 0;
        for(int i=1;i<_N;i++){
            
            int temp1 = p2(i); //salvo il primo valore del padre
            bool old1 = false;

            for(int j=0; j<a+k; j++){
                if(temp1 == son1(j)){ //se c'è già nei valori del figlio passo al valore successivo
                    old1 = true ;
                }
            }
            //se non c'è già nei valori del figlio, lo aggiungo subito dopo il cut
            //k aumenta cosi il nuovo valore verra cercato confrontandolo anche con quest'ultimo appena salvato
            if(old1 == false) {
                son1(a+k) = temp1;
                k ++ ;
            }
        }

        //analgo per il secondo figlio
        int l = 0 ; 
        for(int i=1; i<_N; i++){
            int temp2 = p1(i);
            bool old2 = false;
            for(int j=0; j<a+l; j++){
                if(temp2 == son2(j)){
                    old2 = true;
                }
            }
            if(old2 == false){
                son2(a+l) = temp2;
                l++;
            }
        }
    }
    //se non c'e nessun crossover i figli rimangno copie dei genitori
    else{
        son1 = p1;
        son2 = p2;
    }
}

void Population::Set_pop(const imat& newpop){

    // controllo dimensioni
    if(newpop.n_rows != _M || newpop.n_cols != _N){
        cerr << "Errore: dimensioni popolazione non corrette" << endl;
        return;
    }
    //nuova pop
    _pop = newpop;
    vec newlen ;
    newlen.set_size(_M);

    //calcolo e assegno il nuovo len
    for(int i=0; i<_M; i++){
        newlen(i) = L1_ind(newpop.row(i));
    }
    _len = newlen ;

}

void Population::Set_ind(int i, const irowvec &v){
    _pop.row(i) = v ; 
}

void Population::Save_stats(int gen){

    ofstream coutf ; 
    coutf.open("OUTPUT/output.dat", ios::app);
    coutf << "     " << gen << setw(12) << _len(0) << setw(12) << HalfMean() << endl;
    coutf.close();
}
void Population::Save_stats_MPI(const vector<double> &v_L1, const vector<double> &v_Lhalf){

    //controllo che i due vettori abbiano la stessa lunghezza(entrambi salvano 1 valore in ogni generazione)
    if(v_L1.size() != v_Lhalf.size()){
        cerr << "PROBLEMA: vettori con lunghezze diverse" << endl ;
        return ; 
    }
    else{
        ofstream coutf ; 
        coutf.open("OUTPUT/output.dat", ios::app);
        
        //stampo i valori su file per ogni generazione
        for(int gen=0; gen< v_L1.size(); gen++){
            coutf << "     " << gen << setw(12) << v_L1[gen] << setw(12) << v_Lhalf[gen] << endl;
        }
        coutf.close();
    }
}

double Population::HalfMean() const{

    double sum = 0.;

    for(int i=0; i<_M/2; i++){
        sum += _len(i);
    }
    return sum / double(_M/2);
}

void Population::Save_path(){

    ofstream couts ;
    couts.open("OUTPUT/best_path.dat", ios::app);
    irowvec path = _pop.row(0);
    //salvo le citta come in L1 , tenendo l'ordine del path finale
    for(int i=0; i<_N; i++){

        int index_city = path(i);
        couts << _cit(index_city,0) << "   " << _cit(index_city,1) << endl;
    }

    //chiudo del ciclo
    couts << _cit(path(0),0) << "  "  << _cit(path(0),1) << endl;
    couts.close();

   // _rnd.SaveSeed(); non viene salvato perchè ne dovrei salvare 11
}

