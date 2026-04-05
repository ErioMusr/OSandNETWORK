#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(){
    int fd1[2];
    pid_t pid;
    char buf[100];
    pipe(fd1);
    printf("p1 closed before read\n");
    char* msg="GG";
    write(fd1[1],msg,strlen(msg)+1);
    close(fd1[1]);
    read(fd1[0], buf, sizeof(buf));
    printf("readed%s\n",buf);
    return 0;
}