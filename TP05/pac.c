#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#define MAX 10
sem_t empty;
sem_t full;
pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
int buf[MAX];
int in=0;
typedef struct{
    char id;
    int num;
}data;


void* fn_producteur(void* arg) {
    printf("Ouverture du usine\n");
    int i=0;
    while(1) {
        sem_wait(&empty);
        pthread_mutex_lock(&lock);
        buf[i]=i;
        i=(i+1) % MAX;
        printf("producer:je cree un nouveau plat\n");
        pthread_mutex_unlock(&lock);
        sem_post(&full);
        sleep(1);
    }
}

/* pour dentiste1 : Nonbre de sieges de la salle d'attente */

void* fn_consumer(void* arg) {
    data* info=(data*)arg;
    printf("Ouverture du consumer %c\n",info->id);
    while(1){
    sem_wait(&full);
    pthread_mutex_lock(&lock);
    printf("consumer %c: pris %d\n",info->id,buf[in]);
    in=(in+1)%MAX;
    pthread_mutex_unlock(&lock);
    sem_post(&empty);
    sleep(1);
    }
    return NULL;
}



void main(void)
{
    /* Thread du dentiste */
    pthread_t t_producteur;
    /* Pointeur sur thread pour les patients */
    pthread_t *pt_consumer;
    /* On crée le dentiste */
    /* creation du thread dentiste */
    // A COMPLETER
    /* Quand l'utilisateur fait un retour de chariot, on lance un client */
    sem_init(&empty, 0, MAX);
    sem_init(&full, 0, 0);
    pthread_create(&t_producteur,NULL,fn_producteur,NULL);
    int i=0;
    while(1)
    {
         // Attend l'appui sur une touche
        
         /* On crée le patient */
        pt_consumer=(pthread_t*)malloc(sizeof(pthread_t));
        data* info=(data*)malloc(sizeof(data));
        info->id=getchar();
        info->num=i;
        i=(i+1) %MAX;
        getchar();
        pthread_create(pt_consumer,NULL,fn_consumer,info);/* creation d'un thread patient */
        // A COMPLETER
    }

    /* Quand le dentiste termine, on quitte */
    pthread_join(t_producteur, NULL);
}
