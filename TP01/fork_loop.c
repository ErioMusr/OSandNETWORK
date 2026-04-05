#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
int main(int argc,char* argv[]){
    int process_number =atoi(argv[1]);
    for(int i=0;i<process_number;i++){
        pid_t pid_f=fork();
        printf("pid=%8d,pid_fils=%8d,ppid=%8d,i=%8d\n",getpid(),pid_f,getppid(),i);
    }
    return 0;
}