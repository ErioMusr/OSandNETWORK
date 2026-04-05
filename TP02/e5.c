#include <signal.h>
#include <unistd.h> 
#include<stdlib.h>
#include<stdio.h>
#include <sys/wait.h>

void handler(int sig){
    printf("SIGNAL %d recu\n",sig);
    if (signal(SIGTERM,handler) == SIG_ERR) perror("Erreur SIGTERM");
        if (signal(SIGKILL,handler) == SIG_ERR){
            printf("impossible de capturer sigkill");
        }
}

int main(){
    signal(SIGUSR1, handler);
    pid_t pid=fork();
    if(pid==0){
        signal(SIGTERM, handler);
        signal(SIGKILL, handler);
        pause();
    }else{
        sleep(1);
        kill(pid,SIGTERM);
        sleep(1);
        kill(pid,SIGKILL);
        }
    
    return 0;
}