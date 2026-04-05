#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(){
    char buf[100];
    int fd;
    while((fd=open("MyTube",O_RDONLY))==-1){
        sleep(1);
    };
    read(fd,buf,sizeof(buf));
    printf("%s\n",buf);
    close(fd);
    fd=open("MyTube",O_WRONLY);
    char* msg="from thread 2";
    write(fd,msg,strlen(msg));
    printf("thread2 writed\n");
    close(fd);
    return 0;
}