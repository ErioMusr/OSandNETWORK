#include <signal.h>
#include <unistd.h> 
#include<stdlib.h>
#include<stdio.h>
#include <sys/wait.h>
void handler(int sig) {
    int status;
    pid_t child_pid = wait(&status);
    printf("%d\n",WIFEXITED(status));
}

int main(){
    pid_t pid=fork();
    if (pid == 0) {
        printf("Fils: Mon PID est %d. Je vais dormir 1s\n", getpid());
        sleep(1);
        printf("Fils: Je me termine.\n");
        exit(0);
    }else {
        signal(SIGCHLD, handler); 
        printf("Pere: J'attends le signal de mon fils\n");
        pause();
        printf("Pere: Mon fils a fini.\n");
    }

    return 0;
}