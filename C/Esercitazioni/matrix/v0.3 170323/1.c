#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/*
Descrizione del programma
Scrivere un programma in C che:
● A. Prenda un input da tastiera (argomenti della funzione
main) costituito da due numeri interi positivi a e b in
[5,20]; un parametro in virgola mobile in doppia precisione
alpha in [10,20], ed un parametro in virgola mobile in doppia
precisione beta in [1,5]. Il programma deve verificare che
i parametri a, b, alpha e beta rispettino le specifiche e
restituire in caso contrario un messaggio di errore.
● B. Si allochi dinamicamente una matrice M di puntatori a
numeri in virgola mobile in doppia precisione di dimensioni a
x b.

● C. Si popoli la matrice nel seguente modo.
○ Si estragga un numero pseudo-casuale in virgola mobile p
in [0,1];
○ se p > 0.2, si popoli l’elemento della matrice con un
puntatore ad un numero pseudo-casuale appartenente
all’intervallo I = [alpha - beta, alpha + beta];
○ altrimenti, ovvero se p <=0.2 si ponga il puntatore a
NULL.
● D. Si allochi un'ulteriore matrice M1 di puntatori a double
di dimensioni b x a, che sia la matrice trasposta della
matrice m. NB: per ogni elemento dalla trasposta si allochi
nuovo spazio in memoria per un double, che potra’ ospitare la
copia del dato (il numero in virgola mobile).
● E. Si stampi infine la matrice M e la sua trasposta M1.
Specifiche
Il programma potra’ essere strutturato in un unico file sorgente,
ma dovra’ contenere almeno le seguenti funzioni:
● readInput: funzione che prende in input l'array di puntatori
a carattere argv della funzione main, controlli che gli
argomenti richiesti siano nei limiti specificati, e
restituisca il record (struct) che contiene tali parametri;
se il controllo non va a buon fine, stampa un messaggio sullo
standard error e termina il programma.
● allocMatrix: funzione che alloca una matrice di puntatori a
double delle dimensioni specificate mediante opportuni
parametri formali e che restituisca tale matrice come dato di
ritorno.
● fillMatrix: funzione che permetta di popolare una matrice di
puntatori a double sulla base delle specifiche al punto C.
● transposeMatrix: funzione che prenda in input la matrice m e
restituisca in output una nuova matrice m1 allocata
dinamicamente che sia la trasposta di m (le righe di m1
saranno quindi popolate con le colonne di m).
● printMatrix: funzione che consenta di stampare una matrice di
puntatori a double.*/

typedef struct parameters{
    int a,b;
    double alpha,beta;
}parameters;

void error(char *s){
    fprintf(stderr,"\nERROR: %s",s);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<5) error("too less pars");

    int a=atoi(argv[1]);
    int b=atoi(argv[2]);
    double alpha=atof(argv[3]);
    double beta=atof(argv[4]);
    // ab [5,20] alpha [10,20] beta [1,5]

    if(a < 5 || a>20 || b < 5 || b>20) error("a or b invalid");
    if(alpha < 10 || alpha >20 || beta < 1 || beta >5) error("alpha or beta invalid");

    parameters *pars=malloc(sizeof(parameters));
    if(!pars) error("unable to allocate pars");
    pars->a=a; pars->b=b;
    pars->alpha=alpha; pars->beta=beta;

    return pars;
}

double ***allocmatrix(int a,int b){
    double ***matrix=(double ***) malloc(a*sizeof(double **));
    
    for(int i=0;i<a;i++){
        matrix[i]=(double **) malloc(b*sizeof(double *));
        for(int j=0;j<b;j++){
            matrix[i][j]=(double *)malloc(sizeof(double));
        }
    }

    return matrix;
}

unsigned int get_random()
{
    static unsigned int m_w = 123456;
    static unsigned int m_z = 789123;
    m_z = 36969 * (m_z & 65535) + (m_z >> 16);
    m_w = 18000 * (m_w & 65535) + (m_w >> 16);
    return (m_z << 16) + m_w;
}

double getdouble(double num,double num2){
    unsigned int n=get_random();
    double d= (double) n/(double) UINT_MAX;

    double d2=d* (num2-num)+num;

    //printf("\n gendouble: %lf",d2);

    return d2;
}

void popula(double ***matrix,parameters *pars){
    for(int i=0;i<pars->a;i++){
        for(int j=0;j<pars->b;j++){
            double p=getdouble(0.0,1.0);
            if(p>0.2){
                double val=getdouble((pars->alpha)-(pars->beta),(pars->alpha)+(pars->beta));
                *matrix[i][j]=val;
            }
            else matrix[i][j]=NULL;
        }
    }

}

double ***trasposeMatrix(double ***matrix, parameters *pars){
    double ***M1=allocmatrix(pars->b,pars->a);
    for(int i=0;i<pars->a;i++){
        for(int j=0;j<pars->b;j++){
            M1[j][i]=matrix[i][j];
        }
    }
    return M1;

}

void printmatrix(double ***matrix, int a, int b){
    for(int i=0;i<a;i++){
        printf("\n");
        for(int j=0;j<b;j++){
            if(matrix[i][j]==NULL) printf(" N");
            else printf(" %.2f",*matrix[i][j]);
        }
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);

    double ***matrix=allocmatrix(pars->a,pars->b);
    popula(matrix,pars);
    printf("\n =====MATRIX=====");
    printmatrix(matrix,pars->a,pars->b);

    printf("\n\n =====TRASP MATRIX=====");
    double ***M1=trasposeMatrix(matrix,pars);
    printmatrix(M1,pars->b,pars->a);

}