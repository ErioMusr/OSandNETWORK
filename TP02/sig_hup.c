#include <signal.h>
#include <unistd.h> 
#include<stdlib.h>
#include<stdio.h>
#include <sys/wait.h>

void handler(int sig){
    FILE *f = fopen("sighup.txt", "w");
    if (f == NULL) {
        perror("Error opening file");
        exit(1);
    }
    fprintf(f, "Signal SIGHUP recu\n");
    fclose(f);
    printf("Signal SIGHUP reçu et enregistre. Fin du programme.\n");
    exit(0);
}

int main() {
    if (signal(SIGHUP, handler) == SIG_ERR) {
        perror("Signal registration failed");
        exit(1);
    }
    printf("Processus PID: %d. En attente de SIGHUP (fermez le terminal)\n", getpid());
    while(1) {
        pause(); 
    }
    return 0;
}