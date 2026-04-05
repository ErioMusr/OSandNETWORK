#include <stdio.h> 
#include <errno.h> 
#include <netinet/in.h> 
#include <string.h> 
#include <stdlib.h> 
#include <arpa/inet.h> 
#include <unistd.h> 

struct Request {
    long numeroCarte;
    int dateExpiration;
    int cryptogramme;
};

void tester_carte(const char* ip, long num, int date, int crypto) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serveur;
    
    serveur.sin_family = AF_INET; 
    serveur.sin_port = htons(5000); 
    inet_aton(ip, &serveur.sin_addr); 
    
    if(connect(sock, (struct sockaddr*)&serveur, sizeof(serveur)) < 0) {
        perror("Connection echouee");
        return;
    }
    
    struct Request req;
    req.numeroCarte = num;
    req.dateExpiration = date;
    req.cryptogramme = crypto;
    
    write(sock, &req, sizeof(req));
    
    int reponse = 0;
    read(sock, &reponse, sizeof(reponse));
    printf("Test Carte [%ld] Date [%d] Crypto [%d] -> Resultat: %d\n", 
           num, date, crypto, reponse);
           
    close(sock);
}

int main(int argc, char** argv) {
    char* ip = "127.0.0.1";
    tester_carte(ip, 23892832, 122026, 2389);
    tester_carte(ip, 00000000, 112021, 2389); 
    tester_carte(ip, 12345678, 112028, 23899); 
    tester_carte(ip, 4012888888881881, 122026, 123); 
    printf("J'ai fini, bye\n"); 
    return 0;
}