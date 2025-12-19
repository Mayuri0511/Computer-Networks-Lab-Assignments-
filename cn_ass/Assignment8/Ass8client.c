#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_IP   "127.0.0.1"
#define BUF_SIZE    1024

static int client_fd;

/* Thread function to listen for server messages */
void *listen_server(void *param) {
    char recv_buf[BUF_SIZE];
    int bytes;

    while (1) {
        bytes = recv(client_fd, recv_buf, BUF_SIZE - 1, 0);
        if (bytes <= 0) {
            printf("\nDisconnected from server.\n");
            break;
        }
        recv_buf[bytes] = '\0';
        printf("\nServer: %s", recv_buf);
        fflush(stdout);
    }

    pthread_exit(NULL);
}

int main(void) {
    struct sockaddr_in server_addr;
    pthread_t listener_thread;
    char send_buf[BUF_SIZE];

    /* Create socket */
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    /* Connect to server */
    if (connect(client_fd,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    printf("✅ Connected to chat server\n");

    /* Start receiver thread */
    if (pthread_create(&listener_thread, NULL, listen_server, NULL) != 0) {
        perror("Thread creation failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    /* Send messages */
    while (fgets(send_buf, BUF_SIZE, stdin) != NULL) {
        send(client_fd, send_buf, strlen(send_buf), 0);
    }

    close(client_fd);
    return 0;
}
