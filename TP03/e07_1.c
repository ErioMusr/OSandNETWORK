#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<time.h>
int main(int argc,char* argv[]){
    mkfifo("MyTube",0660);
    int fd=open("MyTube",O_WRONLY);
    time_t now;
    while (1)
    {
        now=time(NULL);
        write(fd,&now,sizeof(time_t));
        printf("time sent %s",ctime(&now));
        sleep(2);
    }
    close(fd);
    unlink("MyTube");
    return 0;
}