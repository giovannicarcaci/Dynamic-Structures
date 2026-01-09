#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char filename[31];
    char a,b;
}parameters;

typedef struct data{
    char str[31];
    struct data *next;
}data;

typedef struct queue{
    struct data *head;
    struct data *tail;
}queue;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(EXIT_FAILURE);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<4) error("invalid pars");
    char a=*argv[2];
    char b=*argv[3];

    if(a>b) error("a>b");

    parameters *pars=malloc(sizeof(parameters));
    pars->a=a;
    pars->b=b;
    strcpy(pars->filename,argv[1]);

    return pars;
}

void enqueue(queue *q, char *str){
    data *new=malloc(sizeof(data));
    strcpy(new->str,str);
    new->next=NULL;

    if(q->tail==NULL){
        q->head = q->tail = new;
    }
    else{
        q->tail->next=new;
        q->tail=new;
    }
}

queue *readFile(parameters *pars){
    FILE *fp=fopen(pars->filename,"r");
    if(!fp) error("cannot open file");

    queue *q=malloc(sizeof(queue));

    char word[31];
    while(fscanf(fp,"%s",word)==1){
        enqueue(q,word);
    }

    fclose(fp);
    return q;
}

char *dequeue(queue *q){
    data *tmp=q->head;
    q->head=q->head->next;
    if(q->head==NULL) q->tail=NULL;
    char *str=malloc(sizeof(char));
    strcpy(str,tmp->str);
    free(tmp);
    return str;
}

void elab(queue *q, parameters *pars){
    data *tmp=q->head;
    while(tmp){
        int len=strlen(tmp->str);
        for(int i=0;i<len;i++){
            if(tmp->str[i]<=pars->b && tmp->str[i]>=pars->a){
                tmp->str[i]='0';
            }
        }
        tmp=tmp->next;
    }
}

void printqueue(queue *q){
    queue *f=q;
    if(q->head==NULL){
        printf("\nempty list");
        return;
    }
    while(q->head){
        printf("\n %s",dequeue(q));
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    queue *q=readFile(pars);
    elab(q,pars);
    printqueue(q);

}