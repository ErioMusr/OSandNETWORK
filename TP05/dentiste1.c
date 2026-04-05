#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#define NB_PLACES 2
sem_t dent;
sem_t pait;
typedef struct{
    char id;
}data;
pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
int en_attante;


void* fn_dentiste(void* arg) {
    printf("Ouverture du cabinet\n");
    while(1) {
        sem_wait(&pait); 
        sem_post(&dent);
        printf("Dentiste:je reçois un nouveau patient\n");
        sleep(2);
        pthread_mutex_lock(&lock);
        en_attante--;
        pthread_mutex_unlock(&lock);
        printf("Dentiste:Au suivant\n");
    }
}

/* pour dentiste1 : Nonbre de sieges de la salle d'attente */

void* fn_patient(void* arg) {
    pthread_mutex_lock(&lock);
    if(en_attante>NB_PLACES){
        printf("Patient : Plus de place, je rentre chez moi\n");
        pthread_mutex_unlock(&lock);
        return NULL;
    }
    printf("Patient : Il reste %d place(s) libre(s)\n",NB_PLACES-en_attante);
    en_attante++;
    pthread_mutex_unlock(&lock);
    sem_post(&pait);
    sem_wait(&dent);
    printf("Patient: Je rentre dans la pièce et me fais soigner\n");
    return NULL;
}



void main(void)
{
    /* Thread du dentiste */
    pthread_t t_dentiste;
    /* Pointeur sur thread pour les patients */
    pthread_t *pt_patients;
    /* On crée le dentiste */
    /* creation du thread dentiste */
    // A COMPLETER
    /* Quand l'utilisateur fait un retour de chariot, on lance un client */
    sem_init(&dent, 0, 0);
    sem_init(&pait, 0, 0);
    pthread_create(&t_dentiste,NULL,fn_dentiste,NULL);
    while(1)
    {
         // Attend l'appui sur une touche
        
         /* On crée le patient */
        pt_patients=(pthread_t*)malloc(sizeof(pthread_t));
        data* info=(data*)malloc(sizeof(data));
        info->id=getchar();
        getchar();
        printf("> Arrivé d'un patient.\n");// allocation de la place mémoire pour un thread
        pthread_create(pt_patients,NULL,fn_patient,info);/* creation d'un thread patient */
        // A COMPLETER
    }

    /* Quand le dentiste termine, on quitte */
    pthread_join(t_dentiste, NULL);
}
