#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char input_file[31];
    float k;
}parameters;

typedef struct nodo{
    char str[255];
    float k;
    struct nodo *next;
    struct nodo *prev;
}nodo;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_file,argv[1]);
    float k=atof(argv[2]);
    if(k<1.0 || k>20.0) error("k not in [1.0,20.0]");
    pars->k=k;
    return pars;
}

int insertnodo(nodo **head,char *str,float p){
    nodo *new=malloc(sizeof(nodo));
    strcpy(new->str,str);
    new->k=p;
    new->next=NULL;
    new->prev=NULL;

    if(*head==NULL){
        *head=new;
        return 1;
    }

    nodo *prev=NULL;
    nodo *tmp=*head;
    while(tmp!=NULL && strcmp(tmp->str,new->str)<0){
        prev=tmp;
        tmp=tmp->next;
    }
    if(!prev){
        new->next=*head;
        (*head)->prev=new;
        *head=new;
        return 1;
    }
    
    prev->next=new;
    new->next=tmp;
    new->prev=prev;
    
    if(tmp){
        tmp->prev=new;
    }

    return 1;
}

nodo *readFile(parameters *pars){
    FILE *fp=fopen(pars->input_file,"r");
    if(!fp) error("cannot open file");

    nodo *head=NULL;

    float k;
    char word[31];

    while(fscanf(fp,"%f",&k)==1 && fscanf(fp,"%s",word)==1){
        if(!insertnodo(&head,word,k)) error("cannot insert node");
    }
    fclose(fp);
    return head;
}

void printlist(nodo *head){
    printf("\n===LIST===\n");
    if(!head){
        printf(" empty list");
        return;
    }
    nodo *tmp=head;
    while(tmp){
        printf(" %s ",tmp->str);
        printf(" %f \n",tmp->k);
        tmp=tmp->next;
    }
}

void elab(nodo *head, float k){
    printf("\n===LIST===\n");
    if(!head){
        printf(" empty list");
        return;
    }
    nodo *tmp=head;
    while(tmp){
        if(tmp->k>k){
            printf(" %s ",tmp->str);
            printf(" %f \n",tmp->k);
        }
        tmp=tmp->next;
    }
}

int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    nodo *head=readFile(pars);
    printlist(head);
    elab(head,pars->k);

    free(pars);

}