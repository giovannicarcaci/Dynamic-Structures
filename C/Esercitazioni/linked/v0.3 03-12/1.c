#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct parameters{
    char filename[31];
    int x,y;
}parameters;

typedef struct person{
    char name[31];
    char surname[31];
    unsigned eta;
}person;

typedef struct node{
    person p;
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<4) error("invalid pars");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->filename,argv[1]);
    int x=atoi(argv[2]);
    int y=atoi(argv[3]);

    //per cui sia x<y, 10 <= x <= 60 e 10 <= y <= 60

    if(x<10 || x>60) error("x invalid, not in [10,60]");
    if(y<10 || y>60) error("y invalid, not in [10,60]");

    pars->x=x; pars->y=y;

    return pars;
}

void insertnodo(node **head,person *p){
    node *new=malloc(sizeof(node));
    new->p=*p;
    new->next=NULL;

    if(*head==NULL){
        *head=new;
        return;
    }

    node *prev=NULL;
    node *tmp=*head;
    while(tmp!=NULL && strcmp(tmp->p.surname,p->surname)<0){
        prev=tmp;
        tmp=tmp->next;
    }
    
    new->next=tmp;
    if(!prev) *head=new;
    else prev->next=new;

}

node *readFile(parameters *pars){

    FILE *fp=fopen(pars->filename,"r");
    if(!fp) error("cannot open file");

    node *head=NULL;

    char name[31];
    char surname[31];
    unsigned eta;


    while(fscanf(fp,"%s %s %u",name,surname,&eta)==3){
        person *p=malloc(sizeof(person));
        strcpy(p->name,name);
        strcpy(p->surname,surname);
        p->eta=eta;
        fflush(stdout);
        insertnodo(&head,p);
    }

    fclose(fp);
    return head;

}

void printlist(node *head){
    node *tmp=head;
    while(tmp){
        printf("\n%s %s %u",tmp->p.name,tmp->p.surname,tmp->p.eta);
        tmp=tmp->next;
    }
}

void removelist(node **head,parameters *pars){
    node *prev=NULL;
    node *tmp=*head;
    node *founded=NULL;
    

    while(tmp!=NULL){
        if(tmp->p.eta<=pars->y && tmp->p.eta>=pars->x){
            founded=tmp;
            if(prev) prev->next=tmp->next;
            else *head=tmp->next;
            printf("\nremoved: %s",founded->p.name);
            tmp=tmp->next;
            if(founded) free(founded);
        }
        else{
            prev=tmp;
            tmp=tmp->next;
        }
    }
    
}


int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    node *head=readFile(pars);
    printlist(head);
    printf("\n\n REMOVE");
    removelist(&head,pars);
    printlist(head);


}