#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* sayhello(void* arg) {
    int id = *(int*)arg;
    printf("Thread Order: %d | PID: %d | pthread_self: %p\n", id, getpid(), (void*)pthread_self());
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    int N=atoi(argv[1]);
    pthread_t thread_id[N];
    for(int i=0;i<N;i++){
    int* id = malloc(sizeof(int));
    *id = i;
    pthread_create(&thread_id[i], NULL, sayhello,id);
    }
    for(int i=0;i<N;i++) {
        pthread_join(thread_id[i], NULL);
    }
    printf(" Je suis le thread principal ");    
    return 0;
}