#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
int sum=0;
pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
void* cal_sum(void* arg) {
    int id = *(int*)arg;
    printf("Thread Order: %d | PID: %d | pthread_self: %p\n", id, getpid(), (void*)pthread_self());
    for(int i=0;i<1000000;i++){
        pthread_mutex_lock(&lock);
        sum+=id;
        pthread_mutex_unlock(&lock);
    }
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    
    int N=atoi(argv[1]);
    pthread_t thread_id[N];
    for(int i=0;i<N;i++){
    int* id = malloc(sizeof(int));
    *id = i;
    pthread_create(&thread_id[i], NULL, cal_sum,id);
    }
    for(int i=0;i<N;i++) {
        pthread_join(thread_id[i], NULL);
    }
    printf("Je suis le thread principal, sum equals %d\n",sum);    
    return 0;
}