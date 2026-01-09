#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 31

typedef struct parameters{
    char inputfile[SIZE];
    char outputfile[SIZE];
    int rows,cols;
}parameters;

double ***allocmatrix(int rows,int cols){
    double ***matrix=(double ***)malloc(rows * sizeof(double **));

    for(int i=0;i<rows;i++){
        matrix[i]=(double**) malloc(cols * sizeof(double *));
    }

    return matrix;
}

double ***readFile(parameters *pars){
    FILE *fp=fopen(pars->inputfile,"r");

    int rows=0,cols=0;
    char token[256];

    while(fgets(token,sizeof(token),fp)!=NULL){
        int curr_cols = 0;
        char *words = strtok(token, " "); // Divide la riga per spazi

        // Conta le colonne della prima riga
        if (rows == 0) {
            while (words != NULL) {
                curr_cols++;
                words = strtok(NULL, " ");
            }
            cols = curr_cols;
        }

        words = strtok(token, " ");
        curr_cols = 0;

        rows++;
    }
    printf("\n righe: %d, colonne: %d \n",rows,cols);
    rewind(fp);

    pars->rows=rows;
    pars->cols=cols;

    double ***matrix=allocmatrix(rows,cols);

    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            matrix[i][j]=(double *)malloc(sizeof(double));
            fscanf(fp,"%lf",matrix[i][j]);
        }
    }

    fclose(fp);
    return matrix;
}

float getMean(double **a,int dim){
    int i=0;
    float s=0;
    while(i<dim){
        s=s+(*a[i]);
        i++;
    }
    return s/i;
}

void delete(double ***matrix, int rows,int cols){
    for(int i=0;i<rows;i++){
        float media=getMean(matrix[i],cols);
        for(int j=0;j<cols;j++){
            if(*matrix[i][j]<media) matrix[i][j]=NULL;
        }
    }
}

double *buildarray(double ***matrix,int rows,int cols){
    double *a=malloc(sizeof(double));
    int count=0;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            if(matrix[i][j]) a[count++]=*matrix[i][j];
        }
    }
    a[count++]=-1;

    return a;
}

void printarray(double *a){
    printf("\n ARRAY\n");
    for(int i=0;a[i]!=-1;i++){
        printf("%lf ",a[i]);
    }
}

void printmatrix(double ***matrix,int rows,int cols){
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            if(matrix[i][j]) printf("%lf ",*matrix[i][j]);
            else printf("N ");
        }
        printf("\n");
    }
}

int main(){
    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->inputfile,"input.txt");

    double ***matrix=readFile(pars);
    printmatrix(matrix,pars->rows,pars->cols);
    delete(matrix,pars->rows,pars->cols);
    printmatrix(matrix,pars->rows,pars->cols);
    double *a=buildarray(matrix,pars->rows,pars->cols);
    printarray(a);



}