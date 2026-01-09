#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILE_SIZE 31

typedef struct parameters{
    char filename[FILE_SIZE];
    int k; //[5,15]
}parameters;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

void print(char *str){
    fprintf(stdout,"\n %s",str);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");
    int k=atoi(argv[2]);
    if(k<5 || k>15) error("k not in [5,15]");
    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->filename,argv[1]);
    pars->k=k;

    return pars;
}

typedef struct node{
    char str[FILE_SIZE];
    struct node *next;
}node;

void push(node **head,char *str){
    node *new=malloc(sizeof(node));
    new->next=NULL;
    strcpy(new->str,str);
    if(*head==NULL) {
        *head=new;
        return;
    }
    else{
        new->next=*head;
        *head=new;
    }
}

char *pop(node **head){
    node *tmp=*head;
    *head=(*head)->next;
    char *str=malloc(sizeof(char));
    strcpy(str,tmp->str);
    free(tmp);

    return str;
}

char *sortWord(char *s) {
    int len = strlen(s);
    int swapped;
    
     while(swapped){
        swapped = 0;
        for (int i = 0; i < len - 1; i++) {
            if (s[i] > s[i + 1]) {
                char temp = s[i];
                s[i] = s[i + 1];
                s[i + 1] = temp;
                swapped = 1;
            }
        }
    } 
    return s;
}

node *buildStack(parameters *pars){
    FILE *fp=fopen(pars->filename,"r");
    if(!fp) error("cannot open file");

    node *stack=NULL;

    char word[31];
    while(fscanf(fp,"%s",word)==1){
        push(&stack,word);
    }

    fclose(fp);
    return stack;
}

void printstack(node **stack,int k){
    while(*stack){
        char *str=pop(stack);
        if(strlen(str)>=k) sortWord(str);
        printf("\n %s",str);
    }
}

int main(int argc,char *argv[]){
    parameters *pars=readPars(argc,argv);
    node *stack=buildStack(pars);
    printstack(&stack,pars->k);
}