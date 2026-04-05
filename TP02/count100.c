#include <signal.h>
#include <unistd.h> 
#include<stdlib.h>
#include<stdio.h>
#include <sys/wait.h>

void handler(int sig){}

int main(){
    signal(SIGUSR1, handler);
    pid_t pid=fork();
    if(pid==0){
        pid_t ppid = getppid();
        for(int i=1;i<=99;i+=2){
            if(i>1)pause();
            printf("%d\n",i);
            kill(ppid, SIGUSR1);
            
        }
    }else{
        for(int i=2;i<=99;i+=2){
            pause();
            printf("%d\n",i);
            kill(pid, SIGUSR1);
            
        }
    }
    return 0;
}