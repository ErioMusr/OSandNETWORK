#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc,char* argv[]){
    char* sourcefile=argv[1];
    char* targetfile=argv[2];
    pid_t s1,s2;
    int fd[2];
    char buff[100];
    char buf[100];
    pipe(fd);
    s1=fork();
    if(s1==0){
        int source=open(sourcefile,O_RDONLY);
        int n=read(source,buff,sizeof(buff));
        close(fd[0]);
        write(fd[1],buff,n);
        close(fd[1]);
        exit(0);
    }
    s2=fork();
    if(s2==0){
        int target=open(targetfile,O_WRONLY);
        close(fd[1]);
        int n=read(fd[0],buf,sizeof(buf));
        write(target,buf,n);
        close(fd[0]);
        exit(0);
    
    }
    close(fd[0]);
    close(fd[1]);
    return 0;
}