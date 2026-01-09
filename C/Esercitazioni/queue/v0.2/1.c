#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char filename[31];
}parameters;

typedef struct node{
    char str[31];
    struct node *next;
}node;

typedef struct queue{
    node *head;
    node *tail;
}queue;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<2) error("invalid pars");
    parameters *pars=malloc(sizeof(parameters));

    strcpy(pars->filename,argv[1]);

    return pars;
}

void enqueue(queue *q,char *str){
    node *new=malloc(sizeof(node));
    strcpy(new->str,str);
    new->next=NULL;
    if(q->head==NULL){
        q->head = q->tail = new;
    }
    else{
        q->tail->next=new;
        q->tail=new;
    }
}

queue *readfile(parameters *pars){
    FILE *fp=fopen(pars->filename,"r");
    if(!fp) error("cannot open file");

    queue *q=malloc(sizeof(queue));
    q->head = q->tail = NULL;

    char word[31];
    while(fscanf(fp,"%s",word)==1){
        enqueue(q,word);
    }

    fclose(fp);
    return q;
}

char *dequeue(queue *q){
    node *tmp=q->head;
    q->head=q->head->next;
    char *str=malloc(31*sizeof(char));
    strcpy(str,tmp->str);
    free(tmp);
    return str;
}

char **buildarray(queue *q){
    node *tmp=q->head;

    char **a=malloc(30*sizeof(char *));
    int i=0;

    while(q->head){
        char *str=dequeue(q);
        printf("\n%s",str);
        a[i]=malloc(31*sizeof(char));
        strcpy(a[i],str);
        i++;
    }
    a[i]=NULL;
    return a;
}

void printarray(char **a){
    int i=0;
    printf("\n ARRAY");
    while(a[i]!=NULL){
        printf("\n %s",a[i++]);
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    queue *q=readfile(pars);
    char **a=buildarray(q);
    printarray(a);
    
}