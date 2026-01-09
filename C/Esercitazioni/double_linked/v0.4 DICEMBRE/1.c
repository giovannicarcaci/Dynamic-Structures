#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 21
#define ARRAYSIZE 200

typedef struct parameters{
    char input_name[SIZE];
    char output_name[SIZE];
}parameters;

typedef struct record{
    char key[SIZE];
    int vowels;
}record;

typedef struct node{
    record r;
    struct node *next;
    struct node *prev;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(EXIT_FAILURE);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_name,argv[1]);
    strcpy(pars->output_name,argv[2]);

    return pars;
}

record *allocarray(){
    record *a=malloc(sizeof(record)*ARRAYSIZE);

    for(int i=0;i<ARRAYSIZE;i++){
        a[i].vowels=-1;
    }

    return a;
}

int countVowels(char *str){
    char vowels[]={'a','e','i','o','u'};
    int len=strlen(str);
    int v=0;
    for(int i=0;i<len;i++){
        for(int j=0;j<5;j++){
            if(str[i]==vowels[j]) v++;
        }
    }

    return v;
}

record *buildArray(char *filename){
    FILE *fp=fopen(filename,"r");
    if(!fp) error("cannot open file");
    
    int i=0;
    record *a=allocarray();
    
    char word[SIZE];
    while(fscanf(fp,"%s",word)==1){
        record n;
        strcpy(n.key,word);
        n.vowels=countVowels(word);
        a[i]=n;
        i++;
    }

    fclose(fp);
    return a;
}

void elab(record *a){
    for(int i=0;i<ARRAYSIZE;i++){
        if(strchr(":,.;",a[i].key[strlen(a[i].key)-1])) a[i].key[strlen(a[i].key)-1] = '\0';
        //else if(strchr(".;:,",a[i].key)) strcpy(a[i].key,'\0');
    }
}

void insertnode(node **head,record *r){
    node *new=malloc(sizeof(node));
    new->next = new->prev = NULL;
    new->r=*r;

    if((*head)==NULL){
        *head=new;
        return;
    }

    node *prev=NULL;
    node *tmp=*head;
    while(tmp!=NULL && tmp->r.vowels>new->r.vowels){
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
    new->prev=prev;
    if(tmp)tmp->prev=new;
}

node *buildList(record *a){
    if(!a) error("invalid record array");

    node *head=NULL;

    for(int i=0;i<ARRAYSIZE;i++){
        if(a[i].vowels>=0){
            record r=a[i];
            insertnode(&head,&r);
        }
    }
    return head;
}

void createSet(node **head) {
    if (!head || !(*head)) return; // Lista vuota

    node *current = *head;

    while (current) {
        node *runner = current->next;

        while (runner) {
            node *nextRunner = runner->next;  // Salviamo il prossimo nodo

            if (strcmp(current->r.key, runner->r.key) == 0) { // Se è un duplicato
                // Se runner non è l'ultimo nodo, aggiorna il puntatore del prossimo nodo
                if (runner->next) runner->next->prev = runner->prev;
                // Se runner non è il primo nodo, aggiorna il puntatore del nodo precedente
                if (runner->prev) runner->prev->next = runner->next;
                else *head = runner->next;  // Se il duplicato è la testa, aggiorniamo head

                free(runner); // Dealloca memoria
            }

            runner = nextRunner; // Avanza runner
        }

        current = current->next; // Avanza current
    }
}

void printlist(node *head){
    printf("\n\n list\n");
    node *tmp=head;
    while(tmp){
        printf("%s ",tmp->r.key);
        printf("%d ",tmp->r.vowels);
        tmp=tmp->next;
    }
}

void printarray(record *a){
    for(int i=0;i<ARRAYSIZE;i++){
        printf("%s ",a[i].key);
        //printf("%d ",a[i].vowels);
    }
}

void save(node *head,char *output){
    FILE *fp=fopen(output,"w");

    node *tmp=head;
    int i=0;
    while(tmp){
        fprintf(fp,"[%s]:[%d] ",tmp->r.key,tmp->r.vowels);
        if(i==5) {
            fprintf(fp,"\n");
            i=0;
        }
        tmp=tmp->next;
        i++;
    }

    fclose(fp);
}

int main(){
    system("clear");
    char filename[]="input.txt";
    record *a=buildArray(filename);
    elab(a);
    printarray(a);
    node *head=buildList(a);
    createSet(&head);
    printlist(head);
    save(head,"output.txt");
}