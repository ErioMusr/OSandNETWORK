#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
#include <semaphore.h>

void handler(int sig){}

int main(int argc,char* argv[]){
    int val;
    FILE *fp = fopen("pid.txt", "w");
    fprintf(fp, "%d", getpid());
    fclose(fp);
    FILE *f = fopen("entier.txt", "r");
    signal(SIGUSR1,handler);
    pause();
    while (1) {
        FILE *f = fopen("entier.txt", "r");
        if (f) {
            if (fscanf(f, "%d", &val) > 0) { 
                printf("Valeur lue : %d\n", val);
            }
            fclose(f);
        } else {
            perror("error writing");
        }
        pause(); 
    }
    return 0;
}