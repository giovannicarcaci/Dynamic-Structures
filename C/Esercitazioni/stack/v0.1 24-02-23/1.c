#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct parameters{
    int n; //[5,10]
    char a,b; //['a','z']
}parameters;

typedef struct node{
    char a;
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(EXIT_FAILURE);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<4) error("invalid pars");
    int n=atoi(argv[1]);
    char a=*argv[2];
    char b=*argv[3];

    if(n<5 || n>10) error("n not in [5,10]");

    parameters *pars=malloc(sizeof(parameters));
    pars->n=n;
    pars->a=a; pars->b=b;

    return pars;
}

void push(node **stack,char a){
    node *new=malloc(sizeof(node));
    new->a=a;
    new->next=NULL;

    if(*stack==NULL){
        *stack=new;
        return;
    }
    else{
        new->next=*stack;
        *stack=new;
    }

}

unsigned int get_random()
{
    static unsigned int m_w = 123456;
    static unsigned int m_z = 789123;
    m_z = 36969 * (m_z & 65535) + (m_z >> 16);
    m_w = 18000 * (m_w & 65535) + (m_w >> 16);
    return (m_z << 16) + m_w;
}

char getVowel(){
    char vocals[]={'a','e','i','o','u'};
    int num=5;

    int pos=rand()%num;
    char c=vocals[pos];

    return c;
}

char getConsonant(){
    char cons=rand()%('z'-'b'-1)+'b';
    while(cons=='e'||cons=='i' || cons=='o' || cons=='u'){
        cons=rand()%('z'-'b'+1)+'b';
    }
    return cons;
}

int getInt(int min,int max){
    int val=rand()%(max-min+1)+min;
    return val;
}

node *build(parameters *pars){
    node *stack=NULL;

    int n=pars->n;
    for(int i=0;i<n;i++){
        int x=getInt(1,9);

        if(x<=4 && x>=1){
            //printf(" [1,4]");
            for(int j=0;j<x;j++){
                char voc=getVowel();
                //printf(" char: %c ",voc);
                if(voc==pars->a) voc='*';
                else if(voc==pars->b) voc='?';
                push(&stack,voc);
            }
            char v=x+'0';
            push(&stack,v);
        }

        else if(x<=9 && x>=5){
            //printf(" [5,9]");
            for(int k=0;k<x;k++){
                char cons=getConsonant();
                //printf(" char: %c ",cons);
                if(cons==pars->a) cons='*';
                else if(cons==pars->b) cons='?';
                push(&stack,cons);
            }
        }
        char v=x+'0';
        push(&stack,v);

    }

    return stack;
}

void printstack(node *stack){
    node *tmp=stack;
    while(tmp){
        printf("%c ",tmp->a);
        tmp=tmp->next;
    }
}

int main(int argc,char *argv[]){
    srand(time(NULL));
    parameters *pars=readPars(argc,argv);
    node *stack=build(pars);
    printstack(stack);


}