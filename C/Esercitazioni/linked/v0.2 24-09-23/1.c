#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct parameters{
    char input_file[31];
    char output_file[31];
}parameters;

typedef struct node{
    char data[255];
    struct node *next;
}node;

void error(char *str){
    fprintf(stderr,"\n ERROR: %s",str);
    exit(1);
}

parameters *readPars(int argc,char *argv[]){
    if(argc<3) error("invalid pars");

    const char *dot = strrchr(argv[1], '.'); 
    if (strcmp(dot + 1, "txt") != 0) error("invalid extension");

    parameters *pars=malloc(sizeof(parameters));
    strcpy(pars->input_file,argv[1]);
    strcpy(pars->output_file,argv[2]);
    return pars;
}

int comparelen(char *str1,char *str2){
    if(strlen(str1)<=strlen(str2)) return -1;
    if(strlen(str1)>=strlen(str2)) return 1;
    return 0;
}

short countvocals(char *str){
    int len=strlen(str);
    int i=0;
    short count=0;
    while(i<len){
        if(str[i]=='a' ||str[i]=='e'||str[i]=='i'||str[i]=='o'||str[i]=='u') count++;
        i++;
    }
    return count;
}

void insertnodo(node **head, char *str){
    node *new=malloc(sizeof(node));
    strcpy(new->data,str);
    new->next=NULL;

    node *prev=NULL;
    node *tmp=*head;

    while(tmp){
        int state=comparelen(tmp->data,new->data);
        if(state==-1){
            prev=tmp;
            tmp=tmp->next;
        }
        if(state==1){
            if(!prev) *head=new;
            else prev->next=new;
            new->next=tmp;
            return;
        }
    }

    if(prev==NULL) *head=new;
    else prev->next=new;

}

void removenodo(node **head,short n){
    node *prev=NULL;
    node *tmp=*head;
    node *deleted=NULL;
    while(tmp){
        if(countvocals(tmp->data)>n){
            printf("%s",tmp->data);
            if(prev) prev->next=tmp->next;
            else *head=tmp->next;
            tmp = tmp->next;
            deleted=tmp;
        }
        else{
            prev=tmp;
            tmp=tmp->next;
            free(deleted);
        }

    }
}

node *readFile(parameters *pars){
    FILE *fp=fopen(pars->input_file,"r");
    if(!fp) error("cannot open input file");

    node *head=NULL;
    char word[255];
    while(fscanf(fp,"%s",word)==1){
        insertnodo(&head,word);
    }
    fclose(fp);
    return head;
}

short *buildA(node *head){
    short *a=malloc(sizeof(short));
    node *tmp=head;
    int i=0;
    while(tmp){
        short voc=countvocals(tmp->data);
        a[i]=voc;
        i++;
        tmp=tmp->next;
    }
    a[i]=-1;
    return a;
}

short GetMedia(short *a){
    short s=0;
    int i;
    for(i=0;a[i]!=-1;i++){
        s=s+a[i];
    }
    printf("\n s: %hu",s);
    return s/i;
}

void filterList(node **head,short *a){
    short media=GetMedia(a);
    printf("\n MEDIA: %hu",media);
    node *tmp=*head;
    while(tmp){
        removenodo(&tmp,media);
        tmp=tmp->next;
    }
}

void printlist(node *head){
    node *tmp=head;
    int i=0;
    while(tmp){
        printf("\n[%d] %s",i,tmp->data);
        tmp=tmp->next;
        i++;
    }
}

void printarray(short *a){
    int i=0;
    while(a[i]!=-1){
        printf("\n a[%d]: %hd",i,a[i]);
        i++;
    }
}

void writefile(node **head,parameters *pars){
    node *tmp=*head;
    FILE *fp=fopen(pars->output_file,"w");
    while(tmp){
        if(tmp->next) fprintf(fp,"%s\n",tmp->data);
        else fprintf(fp,"%s ",tmp->data);
        tmp=tmp->next;
    }
    fclose(fp);
}

int main(int argc,char *argv[]){
    system("clear");
    parameters *pars=readPars(argc,argv);
    node *head=readFile(pars);
    printlist(head);
    short *a=buildA(head);
    printarray(a);
    filterList(&head,a);
    printlist(head);
    writefile(&head,pars);

}