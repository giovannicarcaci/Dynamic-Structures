#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char input_file[31];
    int k;
}parameters;

typedef struct node{
    char str[31];
    struct node *prev;
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_file,argv[1]);
    int k=atoi(argv[2]);
    if(k<7 || k>13) error("k not in [7,13]");
    pars->k=k;
    return pars;
}

void insertnodo(node **head,char *str){
    node *new=malloc(sizeof(node));
    if(!new) error("cannot allocate new node");
    strcpy(new->str,str);
    new->next=NULL;
    new->prev=NULL;

    node *prev=NULL;
    node *tmp=*head;

    if(*head==NULL){ //insert in head
        *head=new;
        return;
    }
    
    while(tmp!=NULL && strcmp(tmp->str,new->str)<0){
        prev=tmp;
        tmp=tmp->next;
    }
    if(!prev){ //inserimento in testa
        new->next=*head;
        (*head)->prev=new;
        *head=new;
        return;
    }
    
    prev->next=new; //inserimento in mezzo
    new->next=tmp;
    new->prev=prev;
    
    if(tmp){ //in queue
        tmp->prev=new;
    }
}

node *readFile(parameters *pars){
    FILE *fp=fopen(pars->input_file,"r");
    if(!fp) error("cannot open file");
    
    node *head=NULL;

    char word[31];
    while(fscanf(fp,"%s",word)==1) insertnodo(&head,word);

    fclose(fp);
    return head;
}

void printlist(node *head){
    node *tmp=head;
    for(int i=0;tmp!=NULL;i++){
        printf("\n [%d]: %s",i,tmp->str);
        tmp=tmp->next;
    }
}

void elab(node *head,int k){
    node *tmp=head;
    for(int i=0;tmp!=NULL;i++){
        if(strlen(tmp->str)>=k) printf("\n [%d]: %s",i,tmp->str);
        tmp=tmp->next;
    }
}

int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    node *head=readFile(pars);
    printlist(head);
    elab(head,pars->k);
}