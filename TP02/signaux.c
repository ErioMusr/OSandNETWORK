#include <signal.h>
#include <unistd.h> 
#include<stdlib.h>
#include<stdio.h>
int counts[NSIG];

void handler(int sig){
    counts[sig]++;
    printf("SIGNAL %d recu %d fois\n",sig,counts[sig]);
}

int main(){
    printf("PID du process : %d\n", getpid());
    for (int i = 0; i < NSIG; i++) counts[i] = 0;
    for (int i = 1; i < NSIG; i++) {
        if (signal(i, handler) == SIG_ERR) {
            printf("Je ne peux pas capturer le signal no %d\n", i);
        }
    }
    while(1) {
        pause(); 
    }
    return 0;
}