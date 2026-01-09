#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char filename[31];
    short n;
    short m;
}parameters;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<2) error("invalid pars");

    const char *dot = strrchr(argv[1], '.'); 
    if (strcmp(dot + 1, "csv") != 0) error("invalid extension");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->filename,argv[1]);
    return pars;
}

short ***allocMatrix(short n,short m){
    short ***matrix= (short ***)malloc(n*sizeof(short **));
    if(!matrix) error("cannot allocate memory for matrix");

    for(int i=0;i<n;i++){
        matrix[i]=(short**)malloc(m*sizeof(short*));
        if(matrix[i]==NULL) error("unable di location memory for matrix[i]");

        for(int j=0;j<m;j++){
            matrix[i][j]=NULL;
        }
    }
    return matrix;
}

void freematrix(short ***matrix, short n){
    for(int i=0;i<n;i++){
        free(matrix[i]);
    }
    free(matrix);
}

short ***readFile(parameters *pars){
    FILE *fp=fopen(pars->filename,"r");
    if(!fp) error("cannot open file");

    short n;
    short m;
    fscanf(fp,"%hu,%hu",&n,&m);
    short ***matrix=allocMatrix(n,m);
    printf("\n %hu %hu ",n,m);

    pars->n=n;
    pars->m=m;

    printf("pars n: %hu",pars->n);


    for(int i=0;i<n;i++){
        printf("\n");
        for(int j=0;j<m;j++){
            matrix[i][j] = (short *)malloc(sizeof(short));
            if (fscanf(fp, "%hd,", matrix[i][j]) != 1) {
                error("Formato del file non corretto");
            }
           printf("%hu ",*matrix[i][j]);
        }
    }

    return matrix;
}

short getMax(short **a,int dim){
    short trovato=0;
    for(int i=0;i<dim;i++){
        if(a[i]!=NULL && *a[i]>trovato) trovato=*a[i];
    }
    return trovato;
}

void bubblesort(short *v,int n){
    int i,k;
    short temp;
    for(i = 0; i<n-1; i++) {
        for(k = 0; k<n-1-i; k++) {
            if(v[k] < v[k+1]) {
            temp = v[k];
            v[k] = v[k+1];
            v[k+1] = temp;
            }
        }
    }
}

short *getArray(short ***matrix,short n,short m){
    short *a=malloc(n*sizeof(short));
    for(int i=0;i<n;i++){
        a[i]=getMax(matrix[i],m);
        printf("\n max: %hd",a[i]);
    }

    bubblesort(a,n);

    return a;

}

void processX(short ***matrix,short *y,short n,short m){
    printf("\n ======PROCESS X");
    for(int i=0;i<n;i++){
        printf("\n");
        for(int j=0;j<m;j++){
            if(*matrix[i][j]>y[i]/3) {
                matrix[i][j]=NULL;  
                printf("* ");
            } 
            else printf("%hd ",*matrix[i][j]);
        }
    }
}

void printarray(short *a,short n){
    printf("\n ========ARRAY ========= [");
    for (int i = 0; i < n; i++) {
        if(i==n-1) printf("%hu", a[i]);
        else printf("%hu,", a[i]);
    }
    printf("]");
}

void printmatrix(short ***matrix,short n,short m){
    printf("\n======MATRIX=====");
    for(int i=0;i<n;i++){
        printf("\n");
        for(int j=0;j<m;j++){
            if(matrix[i][j]==NULL) printf("- ");
            else printf("%hd ",*matrix[i][j]);
        }
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    short ***matrix=readFile(pars);
    short *a=getArray(matrix,pars->n,pars->m);
    printarray(a,pars->n);
    processX(matrix,a,pars->n,pars->m);
    printmatrix(matrix,pars->n,pars->m);

    freematrix(matrix,pars->n);

}