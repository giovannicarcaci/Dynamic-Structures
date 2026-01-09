#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Specifiche

- readInput: funzione che prende in input il vettore argv e il numero argc della funzione main(),
controlli la presenza ed i requisiti degli argomenti e li inserisca in un record (struct) da
restituire allo user code (funzione main). La funzione deve gestire correttamente gli errori
relativi a input non corretti;

- readFile: funzione per la lettura del contenuto del file. La funzione prende in input il nome
del file da leggere e restituisce un riferimento alla testa della lista concatenata.

- getMax: funzione che calcola il saldo massimo contenuto nella lista.

- removeAccount: funzione che esegue l’operazione di “rimozione” dell’account con valore
massimo di 𝑥 dalla lista come specificato nel punto C.

- writeFile: funzione per la scrittura del contenuto di una lista su file come specificato nel punto
E.
*/

typedef struct parameters{
    char input_file[31];
    char output_file[31];
}parameters;

typedef struct person{
    char nome[255];
    char cognome[255];
    int num_conto;
    int anno_apertura;
    float saldo;
}person;

typedef struct node{
    struct person p;
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"ERROR: %s",str);
    exit(1);
}

void printperson(node *tmp){
    printf(" %s %s %d %d %f",tmp->p.nome,tmp->p.cognome,tmp->p.num_conto,tmp->p.anno_apertura,tmp->p.saldo);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("insufficient pars");

    const char *dot = strrchr(argv[1], '.'); 
    if (strcmp(dot + 1, "txt") != 0) error("invalid extension");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_file,argv[1]);
    strcpy(pars->output_file,argv[2]);
    return pars;
}

int compare(int num,int num2){
    if(num>=num2) return 1;
    if(num<=num2) return -1;
    if(num==num2) return 0;
}

void insertnodo(node **head,person *p){
    node *new=malloc(sizeof(node));
    new->next=NULL;
    new->p=*p;

    node *prev=NULL;
    node *curr=*head;
    while(curr){
        int state=compare(curr->p.anno_apertura,p->anno_apertura);
        if(state==-1){
            prev=curr;
            curr=curr->next;
        }
        if(state==1){
            new->next=curr;
            if(!prev) *head=new;
            else prev->next=new;
            return;
        }
    }

    if(prev==NULL) *head=new;
    else prev->next=new;
}

void *removenodo(node **head,person p){
    node *prev=NULL;
    node *tmp=*head;
    node *founded=NULL;
    while(tmp){
        if(tmp->p.num_conto==p.num_conto){
            founded=tmp;
            if(prev) prev->next=tmp->next;
            
            else *head=tmp->next;
        }
        prev=tmp;
        tmp=tmp->next;
    }
    printf("\n REMOVED: "); printperson(founded);
    free(founded);
}

node *readFile(parameters *pars){

    FILE *fp=fopen(pars->input_file,"r");
    if(!fp) error("cannot open input file");

    char nome[255];
    char cognome[255];
    int num_conto;
    int anno_apertura;
    float saldo;

    node *head=NULL;
    int i=0;
    printf("\n read: ");

    while(fscanf(fp,"%s %s %d %d %f",nome,cognome,&num_conto,&anno_apertura,&saldo)==5){
        person *p=malloc(sizeof(person));
        strcpy(p->nome,nome);
        strcpy(p->cognome,cognome);
        p->num_conto=num_conto;
        p->anno_apertura=anno_apertura;
        p->saldo=saldo;
        fflush(stdout);
        insertnodo(&head,p);
        printf(" %d",i);
        i++;
    }
    fclose(fp);
    return head;
}

float maxSALDO(node **head){
    node *tmp=*head;
    float trovato=0;
    while(tmp!=NULL){
        if(tmp->p.saldo>trovato) trovato=tmp->p.saldo;
        tmp=tmp->next;
    }
    free(tmp);
    return trovato;
}

int qty_elem(node **head){
    int i=0;
    node *tmp=*head;
    while(tmp){
        tmp=tmp->next;
        i++;
    }
    return i;
}

float anzianita(int annocurr, int anno_op){
    float fattore=(annocurr-anno_op)/5;
    //if(fattore >1.0) return 1.0;
    //else return fattore;
    return (fattore > 1.0) ? 1.0 : fattore;
}

void higherP(node **head){
    float m=maxSALDO(head);
    float x=0;
    node *tmp=*head;
    node *founded=NULL;
    int i=0;
    while(tmp!=NULL){
        //printf("\n i: %d",i);
        float y=anzianita(2023,tmp->p.anno_apertura) * (tmp->p.saldo)/m;
        if(x<y) {
            x=y;
            founded=tmp;
        }
        //printf(" \n--x: %f --y: %f",x,y);
        tmp=tmp->next;
    }
    
    if(founded) removenodo(head,founded->p);
}

void puntoc(node **head){
    int h=qty_elem(head);
    h=h/2;
    for(int i=0;i<h;i++){
        higherP(head);
    }
}

void writefile(node **head,parameters *pars){
    node *tmp=*head;
    FILE *fp=fopen(pars->output_file,"w");

    while(tmp){
        fprintf(fp,"%s %s %d %d %f",tmp->p.nome,tmp->p.cognome,tmp->p.num_conto,tmp->p.anno_apertura,tmp->p.saldo);
        if(tmp->next) fprintf(fp,"\n");
        tmp=tmp->next;
    }
}

void printlist(node *head){
    printf("\n ======LISTT");
    node *tmp=head;
    int i=0;
    while(tmp){
        //printf("\n [%d]: %s %s %d %d %f",i,tmp->p.nome,tmp->p.cognome,tmp->p.num_conto,tmp->p.anno_apertura,tmp->p.saldo);
        printf("\n [%d]: ",i);
        printperson(tmp);
        tmp=tmp->next;
        i++;
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    node *head=readFile(pars);
    printlist(head);

    puntoc(&head);
    printlist(head);

    writefile(&head,pars);
}