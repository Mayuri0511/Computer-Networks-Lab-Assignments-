#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_PORT 8080
#define MAX_USERS   20
#define BUF_SIZE    1024

static int users[MAX_USERS];
static int active_users = 0;
static pthread_mutex_t users_mutex = PTHREAD_MUTEX_INITIALIZER;

/* Send message to all clients except sender */
void send_to_all(const char *text, int sender_fd) {
    pthread_mutex_lock(&users_mutex);

    for (int i = 0; i < active_users; i++) {
        if (users[i] != sender_fd) {
            send(users[i], text, strlen(text), 0);
        }
    }

    pthread_mutex_unlock(&users_mutex);
}

/* Append message to log file with timestamp */
void write_log(const char *text) {
    FILE *logf = fopen("log.txt", "a");
    if (!logf) return;

    time_t t = time(NULL);
    fprintf(logf, "[%s] %s\n", ctime(&t), text);
    fclose(logf);
}

/* Thread routine for each client */
void *handle_client(void *arg) {
    int client_fd = *(int *)arg;
    free(arg);

    char msg[BUF_SIZE];
    int bytes;

    while ((bytes = recv(client_fd, msg, BUF_SIZE - 1, 0)) > 0) {
        msg[bytes] = '\0';

        write_log(msg);
        send_to_all(msg, client_fd);
    }

    /* Remove client */
    pthread_mutex_lock(&users_mutex);
    for (int i = 0; i < active_users; i++) {
        if (users[i] == client_fd) {
            users[i] = users[active_users - 1];
            active_users--;
            break;
        }
    }
    pthread_mutex_unlock(&users_mutex);

    close(client_fd);
    pthread_exit(NULL);
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in srv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);

    /* Create server socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Configure server */
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_addr.s_addr = INADDR_ANY;
    srv_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("💬 Chat server running on port %d...\n", SERVER_PORT);

    while (1) {
        client_fd = accept(server_fd,
                           (struct sockaddr *)&cli_addr,
                           &cli_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected\n");

        pthread_mutex_lock(&users_mutex);
        if (active_users < MAX_USERS) {
            users[active_users++] = client_fd;
        }
        pthread_mutex_unlock(&users_mutex);

        pthread_t tid;
        int *fd_ptr = malloc(sizeof(int));
        *fd_ptr = client_fd;

        if (pthread_create(&tid, NULL, handle_client, fd_ptr) != 0) {
            perror("Thread creation failed");
            close(client_fd);
            free(fd_ptr);
        }
    }

    close(server_fd);
    return 0;
}
