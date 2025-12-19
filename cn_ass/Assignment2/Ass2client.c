#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP   "10.0.0.1"
#define SERVER_PORT 8080
#define BUF_SIZE    1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];

    /* Create socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid server IP address");
        close(sock);
        exit(EXIT_FAILURE);
    }

    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    /* Get input from user */
    printf("Enter fruit name and quantity: ");
    if (fgets(buffer, BUF_SIZE, stdin) == NULL) {
        perror("Input error");
        close(sock);
        exit(EXIT_FAILURE);
    }

    /* Send data to server */
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("Send failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    /* Receive response from server */
    memset(buffer, 0, BUF_SIZE);
    if (recv(sock, buffer, BUF_SIZE - 1, 0) < 0) {
        perror("Receive failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("\nServer Response:\n%s\n", buffer);

    /* Close socket */
    close(sock);
    return 0;
}
