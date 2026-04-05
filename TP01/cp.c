#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
int main(int argc,char* argv[]){
    char* originfilepath =argv[1];
    char* targetfilepath =argv[2];
    int originfile=open(originfilepath,O_RDONLY);
    char buf[1000];
    int n = read(originfile,buf,sizeof(buf));
    int targetfile=open(targetfilepath,O_WRONLY);
    int m = write(targetfile,buf,n);
    close(originfile);
    close(targetfile);
    return 0;
}