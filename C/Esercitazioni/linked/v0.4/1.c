#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 31

typedef struct parameters{
    char inputfile[SIZE];
    char outputfile[SIZE];
}parameters;

typedef struct node{
    char word[SIZE];
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(EXIT_FAILURE);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    const char *dot = strrchr(argv[1], '.'); 
    if (strcmp(dot + 1, "txt") != 0) error("invalid extension");

    const char *dot2 = strrchr(argv[2], '.'); 
    if (strcmp(dot2 + 1, "output") != 0) error("invalid extension");


    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->inputfile,argv[1]);
    strcpy(pars->outputfile,argv[2]);
    return pars;
}

void insertnodo(node **head,char *str){
    node *new=malloc(sizeof(node));
    strcpy(new->word,str);
    new->next=NULL;

    if(!(*head)){
        *head=new;
        return;
    }

    node *prev=NULL;
    node *tmp=*head;
    while(tmp!=NULL && strcmp(tmp->word,new->word)<0){
        prev=tmp;
        tmp=tmp->next;
    }

    if(!prev){
        new->next=*head;
        *head=new;
        return;
    }

    new->next=tmp;
    if(prev) prev->next=new;
}

node *buildList(char *filename){
    FILE *fp=fopen(filename,"r");
    if(!fp) error("cannot open file");

    node *head=NULL;

    char word[SIZE];
    while(fscanf(fp,"%s",word)==1){
        insertnodo(&head,word);
    }

    fclose(fp);
    return head;
}

short countVowels(char *str){
    int len=strlen(str);
    short vowels=0;
    for(int i=0;i<len;i++){
        if(strchr("aeiou",str[i])) vowels++;
    }

    return vowels;
}

short *buildArray(node *head){
    short *a=malloc(sizeof(short));
    int i=0;
    node *tmp=head;
    while(tmp){
        a[i]=countVowels(tmp->word);
        i++;
        tmp=tmp->next;
    }
    a[i]=-1;

    return a;
}

float getMedia(short *a){
    int i=0;
    float s=0;
    while(a[i]!=-1){
        s=s+a[i];
        i++;
    }

    return s/i;
}

void delete(node **head,short *a){
    float media=getMedia(a);
    printf("\n MEDIA: %f \n",media);

    node *prev=NULL;
    node *tmp=*head;
    while(tmp){
        node *next=tmp->next;
        if(countVowels(tmp->word)>media){
            node *dio=tmp;
            if(prev) prev->next=tmp->next;
            else (*head)=(*head)->next;
            free(dio);
        }
        else prev=tmp;

        tmp=next;
    }
}

void printarray(short *a){
    printf("\n ARRAY short \n");
    for(int i=0;a[i]!=-1;i++){
        printf("%hu ",a[i]);
    }
}

void printlist(node *head){
    node *tmp=head;
    while(tmp){
        printf("\n %s",tmp->word);
        tmp=tmp->next;
    }
}

void writeFile(node *head,char *output){
    FILE *fp=fopen(output,"w");
    if(!fp) error("cannot open file");

    node *tmp=head;
    while(tmp){
        fprintf(fp,"%s\n",tmp->word);
        tmp=tmp->next;
    }

    fclose(fp);
}

int main(int argc,char *argv[]){

    parameters *pars=readPars(argc,argv);
    node *head=buildList(pars->inputfile);
    printlist(head);
    short *a=buildArray(head);
    printarray(a);
    delete(&head,a);
    printlist(head);
    writeFile(head,pars->outputfile);


}