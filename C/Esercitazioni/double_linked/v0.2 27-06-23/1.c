#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 31

typedef struct parameters{
    char filename[SIZE];
    float f;
}parameters;

typedef struct record{
    float v;
    char str[SIZE];
}record;

typedef struct node{
    record r;
    struct node *next;
    struct node *prev;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("insufficient pars");

    float f=atof(argv[2]);
    if(f<1.0 || f>20.0) error("invalid f, not it [1.0,20.0]");

    parameters *pars=malloc(sizeof(parameters));
    if(!pars) error("failure while allocate parameters");
    strcpy(pars->filename,argv[1]);
    pars->f=f;
    return pars;
}

void insertnodo(node **head,record *r){
    node *new=malloc(sizeof(node));
    new->r=*r;
    new->next= new->prev= NULL;

    if(*head==NULL){
        *head=new;
        return;
    }

    node *tmp=*head;
    node *prev=NULL;
    while(tmp!=NULL && strcmp(tmp->r.str,r->str)<0){
        prev=tmp;
        tmp=tmp->next;
    }

    if(!prev){
        new->next=*head;
        *head=new;
        return;
    }

    new->next=tmp;
    tmp->prev=new;
    if(prev) prev->next=new;
    new->prev=prev;


}

node *readFile(char *filename){
    FILE *fp=fopen(filename,"r");
    if(!fp) error("failure while open file");

    node *head=NULL;

    float f;
    char word[SIZE];
    while(fscanf(fp,"%f",&f)==1 && fscanf(fp,"%s",word)==1){
        record r;
        strcpy(r.str,word);
        r.v=f;
        //printf("\n Letti: %f %s",r.v,r.str);
        insertnodo(&head,&r);
    }

    fclose(fp);
    return head;
}

void printlist(node *head){
    node *tmp=head;
    while(tmp!=NULL){
        printf("\n %f",tmp->r.v);
        printf("\n %s",tmp->r.str);
        tmp=tmp->next;
    }
}

void elab(node *head,float f){
    printf("\n\n ELAB");
    node *tmp=head;
    while(tmp!=NULL){
        if(tmp->r.v>=f){
            printf("\n %f",tmp->r.v);
            printf("\n %s",tmp->r.str);
        }
        tmp=tmp->next;
    }
}

int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    node *head=readFile(pars->filename);
    printlist(head);
    elab(head,pars->f);
}