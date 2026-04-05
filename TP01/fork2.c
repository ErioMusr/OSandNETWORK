#include <unistd.h> 
#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h> 
int main(){
    pid_t pid=fork();
    if(pid<0){
        printf("error");
        exit(1);
    }
    if(pid==0){
        printf("child:%d\n",getpid());
        printf("child's father:%d\n",getppid());
        exit(100);
    }
    printf("father:%d\n",getpid());
    printf("grandfather:%d\n",getppid());
    int status;
    waitpid(pid,&status,0);
    printf("exitcode?%d",WIFEXITED(status));
    printf("statuscode?%d",WEXITSTATUS(status));
    return 0;
}