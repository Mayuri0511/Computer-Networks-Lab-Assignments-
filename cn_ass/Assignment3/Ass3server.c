#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUF_SIZE 1024
#define MAX_CLIENTS 50
#define MAX_FRUITS 3

/* Fruit structure */
struct Fruit {
    char name[20];
    int quantity;
    char last_sold[50];
};

/* Client structure */
struct ClientInfo {
    char ip[20];
    int port;
};

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    /* Fruit inventory */
    struct Fruit fruits[MAX_FRUITS] = {
        {"Apple",  20, "Never"},
        {"Banana", 30, "Never"},
        {"Orange", 25, "Never"}
    };

    /* Client list */
    struct ClientInfo customers[MAX_CLIENTS];
    int customer_count = 0;

    /* Create UDP socket */
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind socket */
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf(" UDP Fruit Store Server running on port %d...\n", SERVER_PORT);

    while (1) {
        /* Receive request */
        memset(buffer, 0, BUF_SIZE);
        if (recvfrom(sockfd, buffer, BUF_SIZE - 1, 0,
                     (struct sockaddr *)&client_addr, &addr_len) < 0) {
            perror("recvfrom failed");
            continue;
        }

        /* Client details */
        char client_ip[20];
        strcpy(client_ip, inet_ntoa(client_addr.sin_addr));
        int client_port = ntohs(client_addr
