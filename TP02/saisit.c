#include <stdlib.h> 
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h> 
#include <semaphore.h>
int main(int argc,char* argv[]){
    char buf[1000];
    int target_pid;
    int f=open("./pid.txt",O_RDONLY);
    ssize_t n = read(f, buf, sizeof(buf) - 1);
    buf[n] = '\0';
    target_pid = atoi(buf);
    close(f);
    int input_val;
    while (1) {
        printf("Saisissez un entier : ");
        if (scanf("%d", &input_val) <= 0) break;
        FILE *f_data = fopen("entier.txt", "w");
        if (f_data) {
            fprintf(f_data, "%d", input_val);
            fclose(f_data); 
            kill(target_pid, SIGUSR1);
            printf("Signal envoyé au PID %d\n", target_pid);
        }
    }
    return 0;
}