#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP   "10.0.0.1"
#define SERVER_PORT 8080
#define BUF_SIZE    1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);
    char buffer[BUF_SIZE];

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

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid server IP address");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Get input from user */
    printf("Enter fruit name and quantity: ");
    if (fgets(buffer, BUF_SIZE, stdin) == NULL) {
        perror("Input error");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Send data to server */
    if (sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&server_addr, addr_len) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Receive response from server */
    memset(buffer, 0, BUF_SIZE);
    if (recvfrom(sockfd, buffer, BUF_SIZE - 1, 0,
                 (struct sockaddr *)&server_addr, &addr_len) < 0) {
        perror("recvfrom failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("\nServer Response:\n%s\n", buffer);

    /* Close socket */
    close(sockfd);
    return 0;
}
