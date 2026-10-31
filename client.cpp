// Client side implementation of UDP client-server model

#include <bits/stdc++.h>
#include <cstdlib>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT     8080
#define MAXLINE  1024
#define NAME_LEN 20
#define CREATION_LEN 50

typedef struct 
{
    int index;
    char name[NAME_LEN];
} payload;

typedef struct
{
    int index;
    char name[NAME_LEN];
    char some_creation_data[CREATION_LEN];
    char start; 
} creation_payload;

int main() {
    int sockfd;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr;

    // payload p;
    creation_payload crp;
    std::cin >> crp.name;
    // memset(&crp.some_creation_data, 'X', 18);
    // crp.some_creation_data[19] = '\0';
    std::cin >> crp.some_creation_data;
    crp.index = -1;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Fill server address info
    servaddr.sin_family = AF_INET;              // IPv4
    servaddr.sin_port   = htons(PORT);          // Server port
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Server IP

    socklen_t len = sizeof(servaddr);


    sendto(sockfd, &crp, sizeof(crp), MSG_CONFIRM,
        (const struct sockaddr *)&servaddr, sizeof(servaddr));

        // Receive reply from server
    int n = recvfrom(sockfd, buffer, MAXLINE, MSG_WAITALL,
                    (struct sockaddr *)&servaddr, &len);


    printf("Server: %d\n", *(int*)buffer);
    crp.index = n;

    int x;
    std::cin >> x;

    crp.start = 1;
    
    sendto(sockfd, &crp, sizeof(crp), MSG_CONFIRM,
        (const struct sockaddr *)&servaddr, sizeof(servaddr));

    memset(buffer, 0, MAXLINE);

    n = recvfrom(sockfd, buffer, MAXLINE, MSG_WAITALL,
                    (struct sockaddr *)&servaddr, &len);

    printf("%d\n", n);
    creation_payload *allcrp = (creation_payload*)malloc(n);
    memcpy(allcrp, buffer, n);

    // Close socket
    close(sockfd);

    return 0;
}