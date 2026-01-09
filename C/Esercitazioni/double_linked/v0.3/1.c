#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct record{
    char key[31];
    int vowels;
}record;

typedef struct parameters{
    char input[31];
    char output[31];
}parameters;

int getvowel(char *str){
    int count=0;
    int len=strlen(str);
    for(int i=0;i<len;i++){
        if(str[i]=='a'||str[i]=='e'||str[i]=='i'||str[i]=='o'||str[i]=='u') count++;
    }

    return count;
}

record *readFile(char *filename,int *size){
    FILE *fp=fopen(filename,"r");

    record *a=malloc(200*sizeof(record));
    int i=0;
    char word[31];
    while (i < 200 && fscanf(fp, "%30s", a[i].key) == 1) {
        a[i].vowels = getvowel(a[i].key);
        i++;
    }

    while(i<200){
        record n;
        n.vowels=-1;
        a[i]=n;
        i++;
    }
    
    *size=i;
    return a;
}

void removed(record *a,int i,int *size){
    for (int j = i; j < *size - 1; j++) {
        a[j] = a[j + 1];  // Sposta gli elementi a sinistra
    }
    (*size)--;

}

void elab(record *a, int *size) {
    int i = 0;
    while (i < (*size)) {
        // Controlla se la chiave è un simbolo isolato
        if (strlen(a[i].key) == 1 && strchr(".;,:", a[i].key[0])) {
            removed(a, i, size);  // Rimuove simboli isolati
        } else {
            // Gestisce parole con simboli attaccati (es. "Colombo,")
            if (strchr(".;,:", a[i].key[strlen(a[i].key) - 1])) {
                a[i].key[strlen(a[i].key) - 1] = '\0';  // Rimuove il simbolo
            }
            i++;  // Passa alla parola successiva
        }
    }
}

void printarray(record *a,int size){
    int i=0;
    printf("\n\n\nsize: %d\n",size);
    while(i<size){
        if(a[i].vowels!=-1)printf(" %s",a[i].key);
        //printf(" %d",a[i].vowels);
        i++;
    }
}

int main(){
    int size;
    record *a=readFile("input.txt",&size);
    printarray(a,size);
    elab(a,&size);
    printarray(a,size);
}