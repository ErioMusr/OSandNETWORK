#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
int main(int argc,char* argv[]){
    char* originfilepath =argv[1];
    char* targetfilepath =argv[2];
    int originfile=open(originfilepath,O_RDONLY);
    off_t pos = lseek(originfile, -1, SEEK_END);
    char t;
    int targetfile=open(targetfilepath,O_WRONLY);
    while(pos>=0){
        read(originfile,&t,1);
        write(targetfile,&t,1);
        pos=lseek(originfile, -2, SEEK_CUR);
    }
    close(originfile);
    close(targetfile);
    return 0;
    
}