#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main() {
    int fd1[2];
    int fd2[2];
    pid_t pid;
    char buf[100];
    pipe(fd1);
    pipe(fd2);
    pid=fork();
    if(pid>0){
        close(fd1[0]);
        close(fd2[1]);
        char* msg="hello son";
        printf("father sent the msg\n");
        write(fd1[1],msg,strlen(msg)+1);
        close(fd1[1]);
        read(fd2[0], buf, sizeof(buf));
        printf("father received msg:%s\n",buf);
        close(fd2[0]);
        wait(NULL);
    }
    else{
        close(fd1[1]);
        close(fd2[0]);
        read(fd1[0], buf, sizeof(buf));
        printf("son received msg:%s\n",buf);
        close(fd1[0]);
        char* msg2="hello father";
        write(fd2[1],msg2,strlen(msg2)+1);
        printf("son sent the msg\n");
        close(fd2[1]);
        exit(0);
    }
    return 0;
}