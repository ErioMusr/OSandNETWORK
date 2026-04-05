#include <unistd.h> 
#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
int main(){
    execlp("ps","ps","aux",(char*) NULL);
    execvp("ps",(char*[]){"ps", "aux", NULL});
    execl("/usr/bin/ps","ps","aux",(char*) NULL);
    execv("/usr/bin/ps",(char*[]){"ps", "aux", NULL});
    return 0;
}