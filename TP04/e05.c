#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#define num 1000000
int sum=0;
int a[num];
int b[num];

typedef struct{
    int offset;
    int length;
}info ;


void* vector_sm(void* arg) {
    long local_sum=0;
    info* data = (info*)arg;
    printf("PID: %d | pthread_self: %p\n", getpid(), (void*)pthread_self());
    for(int i=data->offset;i<data->offset+data->length;i++){
        local_sum+=a[i]*b[i];
    }
    return (void*)local_sum;
}


int main(int argc, char* argv[]) {
    for(int i=0;i<num;i++){
        a[i]=1;
        b[i]=2;
    }
    long total_sum=0;
    int sum=0;
    int N=atoi(argv[1]);
    pthread_t thread_id[N];
    int offset=0;
    for(int i=0;i<N;i++){
        info* data = malloc(sizeof(info));
        data->length=num/N;
        data->offset=offset;
        offset=offset+data->length;
        pthread_create(&thread_id[i], NULL, vector_sm,data);
    }
    for(int i=0;i<N;i++) {
        void* res;
        pthread_join(thread_id[i], &res);
        total_sum+=(long)res;
    }
    printf("Je suis le thread principal, sum equals %d\n",total_sum);    
    return 0;
}