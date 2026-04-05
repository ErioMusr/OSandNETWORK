#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<time.h>
int main(){
    char buf[100];
    int fd;
    time_t now;
    while((fd=open("MyTube",O_RDONLY))==-1){
        sleep(1);
    };
    while(1){
        read(fd,&now,sizeof(time_t));
        read(fd,&now,sizeof(time_t));
        printf("time received: %s",ctime(&now));
        sleep(4);
    }
    close(fd);
    return 0;
}