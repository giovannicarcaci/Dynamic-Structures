#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char file_name[31];
    int k;
}parameters;

typedef struct record{
    char event_code[31];
    char place_name[31];
    unsigned max_Capacity;
}record;

typedef struct node{
    record p;
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<2){
        fprintf(stderr,"\n invalid pars");
        exit(1);
    }

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->file_name,argv[1]);
    int k=atoi(argv[2]);

    if(k<5 || k>10) {
        fprintf(stderr,"\n invalid n");
        exit(1);
    }

    pars->k=k;

    return pars;
}

void insertRecord(node **head,record *p){
    node *new=malloc(sizeof(node));
    new->p=*p;
    new->next=NULL;

    if(*head==NULL){
        *head=new;
        return;
    }

    node *prev=NULL;
    node *tmp=*head;
    while(tmp!=NULL && strcmp(tmp->p.event_code,p->event_code)<0){
        prev=tmp;
        tmp=tmp->next;
    }
    
    new->next=tmp;
    if(!prev) *head=new;
    else prev->next=new;

}

node *buildList(parameters *pars){

    FILE *fp=fopen(pars->event_file,"r");
    if(!fp) error("cannot open file");

    node *head=NULL;

    char eventcode[31];
    char placename[31];
    unsigned capacity;


    while(fscanf(fp,"%s %s %u",eventcode,placename,&capacity)==3){
        record *p=malloc(sizeof(record));
        strcpy(p->event_code,eventcode);
        strcpy(p->place_name,placename);
        p->max_Capacity=capacity;
        fflush(stdout);
        insertnodo(&head,p);
    }

    fclose(fp);
    return head;

}

void printlist(node *head){
    node *tmp=head;
    while(tmp){
        printf("\n%s %s %u",tmp->p.event_code,tmp->p.place_name,tmp->p.max_Capacity);
        tmp=tmp->next;
    }
}


int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    node *head=buildList(pars);
    printlist(head);
    printf("\n\n REMOVE");
    removelist(&head,pars);
    printlist(head);


}