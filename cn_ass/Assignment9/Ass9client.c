#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_IP   "10.0.0.1"
#define BUF_SIZE    1024

int main(void) {
    int client_fd;
    struct sockaddr_in srv_addr;
    char io_buf[BUF_SIZE];
    char action[20], file_name[100];
    FILE *file_ptr;
    clock_t t_start, t_end;

    /* Create TCP socket */
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Server configuration */
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &srv_addr.sin_addr);

    /* Connect to server */
    if (connect(client_fd,
                (struct sockaddr *)&srv_addr,
                sizeof(srv_addr)) < 0) {
        perror("Connection failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    /* Read user request */
    printf("Enter request [DOWNLOAD / UPLOAD] followed by filename: ");
    scanf("%19s %99s", action, file_name);

    /* Send command to server */
    snprintf(io_buf, BUF_SIZE, "%s %s", action, file_name);
    send(client_fd, io_buf, strlen(io_buf), 0);

    /* Handle DOWNLOAD */
    if (!strcmp(action, "DOWNLOAD")) {

        file_ptr = fopen(file_name, "wb");
        if (!file_ptr) {
            perror("File open failed");
            close(client_fd);
            exit(EXIT_FAILURE);
        }

        t_start = clock();
        int rcv_bytes;

        while ((rcv_bytes = recv(client_fd, io_buf, BUF_SIZE, 0)) > 0) {
            fwrite(io_buf, 1, rcv_bytes, file_ptr);
            if (rcv_bytes < BUF_SIZE)
                break;
        }

        t_end = clock();
        fclose(file_ptr);

        printf("✔ Download finished successfully\n");
        printf("Transfer time (client): %.4f seconds\n",
               (double)(t_end - t_start) / CLOCKS_PER_SEC);
    }

    /* Handle UPLOAD */
    else if (!strcmp(action, "UPLOAD")) {

        file_ptr = fopen(file_name, "rb");
        if (!file_ptr) {
            perror("File open failed");
            close(client_fd);
            exit(EXIT_FAILURE);
        }

        t_start = clock();
        size_t read_bytes;

        while ((read_bytes = fread(io_buf, 1, BUF_SIZE, file_ptr)) > 0) {
            send(client_fd, io_buf, read_bytes, 0);
        }

        t_end = clock();
        fclose(file_ptr);

        printf("✔ Upload finished successfully\n");
        printf("Transfer time (client): %.4f seconds\n",
               (double)(t_end - t_start) / CLOCKS_PER_SEC);
    }

    else {
        printf("Invalid command\n");
    }

    close(client_fd);
    return 0;
}
