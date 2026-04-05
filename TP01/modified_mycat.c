#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
int main(int argc,char* argv[]){
    char buf[1000];
    char* targetfilepath =argv[1];
    int targetfile=open(targetfilepath,O_WRONLY);
    ssize_t input;
    while ((input=read(0, buf, sizeof(buf)))>0)
    {
        if (write(targetfile, buf, input) == -1) {
            perror("write error");
            exit(1);
        }
    }
    close(targetfile);
    return 0;
}