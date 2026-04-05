#include <stdio.h> 
#include <errno.h> 
#include <netinet/in.h> 
#include <string.h> 
#include <stdlib.h> 
#include <arpa/inet.h> 
#include <unistd.h> 
#include <time.h>

struct Request {
    long numeroCarte;
    int dateExpiration;
    int cryptogramme;
};

int main(int argc, char **argv) {
    int sock = 0;
    struct sockaddr_in serveur;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    serveur.sin_family = AF_INET; 
    serveur.sin_port = htons(5000); 
    serveur.sin_addr.s_addr = INADDR_ANY;
    
    if(bind(sock, (struct sockaddr*)&serveur, sizeof(serveur)) < 0) {
        perror("Bind failed");
        exit(1);
    }
    
    listen(sock, 5);
    printf("Serveur en ecoute sur le port 5000 (sans concurrence)...\n");
    
    while(1) {
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        int sock_pipe;
        
        sock_pipe = accept(sock, (struct sockaddr*)&client, &len);
        if(sock_pipe < 0) continue;

        struct Request req;
        if(read(sock_pipe, &req, sizeof(req)) <= 0) {
            close(sock_pipe);
            continue;
        }

        long numeroCarte = req.numeroCarte;
        int dateExpiration = req.dateExpiration;
        int cryptogramme = req.cryptogramme;
        
        printf("Requete reçue de (%s:%d) -> Carte: %ld, Date: %d, Crypto: %d\n", 
               inet_ntoa(client.sin_addr), ntohs(client.sin_port), 
               numeroCarte, dateExpiration, cryptogramme);
        
        int est_valide = 1;

        char convert[256];
        sprintf(convert, "%ld", numeroCarte);
        int len_str = strlen(convert);
        long local_sum = 0;
        
        for(int i = len_str - 1; i >= 0; i--) {
            int val = convert[i] - '0';
            int distance = (len_str - 1) - i; 
            
            if(distance % 2 == 1) { 
                val *= 2;
                if(val >= 10) {
                    val = (val % 10) + (val / 10);
                }
            }
            local_sum += val;
        }
        
        if(local_sum % 10 != 0) {
            est_valide = 0;
            printf(" -> Échec: Luhn invalide (Somme=%ld)\n", local_sum);
        }

        if(est_valide) {
            int month, year = 0;
            if(dateExpiration > 9999) {
                month = dateExpiration / 10000;
                year = dateExpiration % 10000;
            } else {
                month = dateExpiration / 100;
                year = (dateExpiration % 100) + 2000; // 假设如 26 代表 2026
            }
            
            time_t now;
            struct tm *tm_now;
            time(&now);
            tm_now = localtime(&now);
            int now_year = tm_now->tm_year + 1900;
            int now_month = tm_now->tm_mon + 1;
            
            if(month <= 0 || month > 12) {
                est_valide = 0;
                printf(" -> Échec: Mois invalide (%d)\n", month);
            } else if((year < now_year) || (year == now_year && month < now_month)) {
                est_valide = 0;
                printf(" -> Échec: Carte expirée (%02d/%d < %02d/%d)\n", month, year, now_month, now_year);
            }
        }

        if(est_valide) {
            if(cryptogramme < 0 || cryptogramme > 9999) {
                est_valide = 0;
                printf(" -> Échec: Cryptogramme invalide (%d)\n", cryptogramme);
            }
        }

        int reponse = est_valide ? 1 : 0;
        write(sock_pipe, &reponse, sizeof(reponse));
        
        printf(" -> Reponse envoyee : %d\n", reponse);
        close(sock_pipe); 
    }
    return 0;
}