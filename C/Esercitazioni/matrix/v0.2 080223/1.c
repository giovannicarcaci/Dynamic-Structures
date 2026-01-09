#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIMFILE 255

typedef struct parameters{
    char input_file[DIMFILE];
    char output_file[DIMFILE];
    int righe;
    int colonne;
}parameters;

void error(char *s){
    fprintf(stderr,"\n ERROR: %s",s);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_file,argv[1]);
    strcpy(pars->output_file,argv[2]);

    return pars;
}

double ***allocmatrix(int righe,int colonne){
    double ***matrix=(double***) malloc(righe * sizeof(double **));

    for(int i=0;i<righe;i++){
        matrix[i]=(double**) malloc(colonne * sizeof(double *));
    }

    return matrix;

}

double ***readFile(parameters *pars){
    FILE *fp=fopen(pars->input_file,"r");

    int rows,cols;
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

    printf("righe: %d, colonne: %d ",rows,cols);
    rewind(fp);
    pars->righe=rows;
    pars->colonne=cols;
    

    double ***matrix=allocmatrix(rows,cols);

    for(int i=0;i<rows;i++){
        //printf("\n");
        for(int j=0;j<cols;j++){
            matrix[i][j] = (double *)malloc(sizeof(double));
            fscanf(fp, "%lf", matrix[i][j]);
            //printf("%f ",*matrix[i][j]);
        }
        
    }
    
    fclose(fp);
    return matrix;
}

double getMedia(double **a,int n){
    double s=0;
    for(int i=0;i<n;i++){
        s=s+*a[i];
    }
    return s/n;
}

void sparsify(double ***matrix,int n,int m){
    for(int i=0;i<n;i++){
        double s=getMedia(matrix[i],m);
        for(int j=0;j<m;j++){
            if(*matrix[i][j]<s){
                free(matrix[i][j]);
                matrix[i][j]=NULL;
            }
        }
    }
}

int collect(double ***matrix,double *a,int n,int m){
    int count=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(matrix[i][j]!=NULL){
                a[count++]=*matrix[i][j];
            }
        }
    }
    return count;
}

void printmatrix(double ***matrix,int n,int m){
    printf("\n======MATRIX=====");
    for(int i=0;i<n;i++){
        printf("\n");
        for(int j=0;j<m;j++){
            if(matrix[i][j]==NULL) printf("- ");
            else printf("%f ",*matrix[i][j]);
        }
    }
}

void printarray(double *a,int dim){
    printf("\n =====ARRAY=== \n");
    for(int i=0;i<dim;i++){
        printf(" %f",a[i]);
    }
}

void freematrix(double ***matrix, int n){
    for(int i=0;i<n;i++){
        free(matrix[i]);
    }
    free(matrix);
}

void writetoFile(double *a,int dim, parameters *pars){
    FILE *fp=fopen(pars->output_file,"w");
    if(!fp) error("cannot open output file");

    for (int i = 0; i < dim; i++) {
        fprintf(fp, "%f ", a[i]);
    }

    fclose(fp);
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    double ***matrix=readFile(pars);
    printmatrix(matrix,pars->righe,pars->colonne);
    sparsify(matrix,pars->righe,pars->colonne);
    printmatrix(matrix,pars->righe,pars->colonne);

    double *a=malloc(pars->righe * pars->colonne * sizeof(double));
    int dim=collect(matrix,a,pars->righe,pars->colonne);
    printarray(a,dim);

    writetoFile(a,dim,pars);

    freematrix(matrix,pars->righe);
    free(a);
}