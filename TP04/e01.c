#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int n;
    long long result;
} ThreadData;

void* sum_routine(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long long sum = 0;
    for (int i = 0; i <= data->n; i++) {
        sum += i;
    }
    data->result = sum;
    pthread_exit(NULL);
}

int main() {
    int N;
    pthread_t thread_id;
    ThreadData data;
    printf("Enter N: ");
    scanf("%d", &N);
    data.n = N;
    pthread_create(&thread_id, NULL, sum_routine, &data);
    pthread_join(thread_id, NULL);
    long long formula_result = (long long)N * (N - 1) / 2;
    printf("sigma sum (0 to %d): %lld\n", N, data.result);
    printf("formula result: %lld\n", formula_result);
    if (data.result == formula_result) {
        printf("equal\n");
    } else {
        printf("not equal\n");
    }

    return 0;
}