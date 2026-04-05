#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc,char* argv[]){
    mkfifo("MyTube",0660);
    int w=atoi(argv[1]);
    int d=atoi(argv[2]);
    int h=atoi(argv[3]);
    int v;
    char buf[100];
    int fd=open("MyTube",O_WRONLY);
    write(fd,&w,sizeof(int));
    write(fd,&d,sizeof(int));
    write(fd,&h,sizeof(int));
    printf("client sent width depth and height\n");
    close(fd);
    fd=open("MyTube",O_RDONLY);
    read(fd,&v,sizeof(int));
    printf("%d cm^3 is required\n",v);
    close(fd);
    unlink("MyTube");
    return 0;
}