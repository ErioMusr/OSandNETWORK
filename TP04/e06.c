#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
sem_t track_resource;
pthread_mutex_t lock_up=PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t lock_down=PTHREAD_MUTEX_INITIALIZER;
int n_up,n_down=0;
int current_direction=-1;
int time_occupied=0;
typedef struct{
    int direction,time,id;
} info;

void* I_Drive(void* arg){
    info* data=(info*)arg;
    if(data->direction==0){
        pthread_mutex_lock(&lock_up);
        n_up++;
        if(n_up==1){
            sem_wait(&track_resource);
            printf("current direction:up\n");
        }
        pthread_mutex_unlock(&lock_up);
        printf("train %d leaving\n",data->id);
        for(int i=data->time;i>0;i--) {
            printf("(Train %d: %ds left)\n",data->id,i);
            sleep(1);
        }
        pthread_mutex_lock(&lock_up);
        n_up--;
        printf("Train %d Arrived at B. Trains remaining in this direction:%d)\n", data->id, n_up);
        if(n_up==0){
            printf("Track <<< Direction up released\n");
            sem_post(&track_resource);
        }
        pthread_mutex_unlock(&lock_up);
        }
        else{
            pthread_mutex_lock(&lock_down);
            n_down++;
            if(n_down==1){
                sem_wait(&track_resource);
                printf("current direction:down\n");
            }
            pthread_mutex_unlock(&lock_down);
            printf("train %d leaving\n",data->id);
            for(int i=data->time;i>0;i--) {
                printf("(Train %d: %ds left)\n",data->id,i);
                sleep(1);
            }
            pthread_mutex_lock(&lock_down);
            n_down--;
            printf("Train %d Arrived at B. Trains remaining in this direction:%d)\n", data->id, n_down);
            if(n_down==0){
                printf("Track <<< Direction down released\n");
                sem_post(&track_resource);
            }
            pthread_mutex_unlock(&lock_down);
    }
    return NULL;
}



int main(int argc, char* argv[]) {
    sem_init(&track_resource, 0, 1);
    int N=atoi(argv[1]);
    pthread_t thread_id[N];
    info data[N];
    for(int i=0;i<N;i++){
    data[i].id = i;
    printf("key in direction and time 0 up 1 down\n");
    scanf("%d %d",&data[i].direction,&data[i].time);
    }
    for(int i=0;i<N;i++){
    pthread_create(&thread_id[i], NULL, I_Drive,&data[i]);
    }
    for(int i=0;i<N;i++) {
        pthread_join(thread_id[i], NULL);
    }
    printf(" Je suis le thread principal ");    
    return 0;
}