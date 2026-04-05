#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#define NUM 5
sem_t fourchette[NUM];
typedef struct{
    char id;
    int num;
}data;

void* fn_dentiste(void* arg){
    while(1){
        sleep(1);
    }
}

void* fn_philosophe(void* arg) {
    data* info=(data*)arg;
    int premier=info->num<(info->num+1)%NUM?info->num:(info->num+1)%NUM;
    int deuxieme=info->num>(info->num+1)%NUM?info->num:(info->num+1)%NUM;
    while(1) {
        sem_wait(&fourchette[premier]);
        printf("philosophe %d :je pris fourchette %d\n",info->num,premier);
        sem_wait(&fourchette[deuxieme]);
        printf("philosophe %d :je pris fourchette %d et je suis en train de mangant\n",info->num,deuxieme);
        sleep(2);
        sem_post(&fourchette[premier]);
        sem_post(&fourchette[deuxieme]);
        printf("philosophe %d:je ai fini, commencer a penser\n",info->num);
        sleep(5);
    }
}





void main(void)
{
    /* Thread du dentiste */
    pthread_t t_dentiste;
    /* Pointeur sur thread pour les patients */
    pthread_t *philosophe;
    /* On crée le dentiste */
    /* creation du thread dentiste */
    // A COMPLETER
    /* Quand l'utilisateur fait un retour de chariot, on lance un client */
    pthread_create(&t_dentiste,NULL,fn_dentiste,NULL);

    for(int i=0;i<NUM;i++){
        sem_init(&fourchette[i],0,1);
    }
    for(int i=0;i<NUM;i++)
    {
         // Attend l'appui sur une touche
         /* On crée le patient */
        philosophe=(pthread_t*)malloc(sizeof(pthread_t));
        data* info=(data*)malloc(sizeof(data));
        info->id=getchar();
        info->num=i;
        getchar();
        printf("> Arrivé d'un philosophe.\n");// allocation de la place mémoire pour un thread
        pthread_create(philosophe,NULL,fn_philosophe,info);/* creation d'un thread patient */
        // A COMPLETER
    }

    /* Quand le dentiste termine, on quitte */
    pthread_join(t_dentiste, NULL);
}
