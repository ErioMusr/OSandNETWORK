#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(){
    char buf[100];
    int fd,w,d,h,v;
    while((fd=open("MyTube",O_RDONLY))==-1){
        sleep(1);
    };
    read(fd,&w,sizeof(int));
    read(fd,&d,sizeof(int));
    read(fd,&h,sizeof(int));
    printf("server received\n");

    v=w*h*d;
    printf("server consider %d is required\n",v);
    close(fd);
    fd=open("MyTube",O_WRONLY);
    write(fd,&v,sizeof(int));
    printf("server returned\n");
    close(fd);
    return 0;
}