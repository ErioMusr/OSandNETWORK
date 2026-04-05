#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(){
    mkfifo("MyTube",0660);
    char buf[100];
    int fd=open("MyTube",O_WRONLY);
    char* msg="from thread 1";
    write(fd,msg,strlen(msg));
    printf("thread1 writed\n");
    close(fd);
    fd=open("MyTube",O_RDONLY);
    read(fd,buf,sizeof(buf));
    printf("%s\n",buf);
    close(fd);
    unlink("MyTube");
    return 0;
}