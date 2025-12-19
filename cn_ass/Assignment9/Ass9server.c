#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUF_SIZE    1024

int main(void) {
    int listen_fd, conn_fd;
    struct sockaddr_in srv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);

    char io_buf[BUF_SIZE];
    char req_type[20], file_path[100];
    FILE *fp = NULL;
    clock_t t_begin, t_finish;

    /* Create TCP socket */
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Server address configuration */
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_addr.s_addr = INADDR_ANY;
    srv_addr.sin_port = htons(SERVER_PORT);

    if (bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("Bind failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) < 0) {
        perror("Listen failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    printf("📁 File transfer server listening on port %d...\n", SERVER_PORT);

    /* Accept client connection */
    conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_len);
    if (conn_fd < 0) {
        perror("Accept failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    /* Receive client command */
    memset(io_buf, 0, BUF_SIZE);
    recv(conn_fd, io_buf, BUF_SIZE - 1, 0);
    sscanf(io_buf, "%19s %99s", req_type, file_path);

    /* Handle DOWNLOAD request */
    if (!strcmp(req_type, "DOWNLOAD")) {

        fp = fopen(file_path, "rb");
        if (!fp) {
            perror("File open failed");
            close(conn_fd);
            close(listen_fd);
            exit(EXIT_FAILURE);
        }

        t_begin = clock();
        size_t bytes_read;

        while ((bytes_read = fread(io_buf, 1, BUF_SIZE, fp)) > 0) {
            send(conn_fd, io_buf, bytes_read, 0);
        }

        t_finish = clock();
        fclose(fp);

        printf("✔ File sent to client successfully\n");
        printf("Server transfer time: %.4f seconds\n",
               (double)(t_finish - t_begin) / CLOCKS_PER_SEC);
    }

    /* Handle UPLOAD request */
    else if (!strcmp(req_type, "UPLOAD")) {

        fp = fopen(file_path, "wb");
        if (!fp) {
            perror("File create failed");
            close(conn_fd);
            close(listen_fd);
            exit(EXIT_FAILURE);
        }

        t_begin = clock();
        int recv_bytes;

        while ((recv_bytes = recv(conn_fd, io_buf, BUF_SIZE, 0)) > 0) {
            fwrite(io_buf, 1, recv_bytes, fp);
            if (recv_bytes < BUF_SIZE)
                break;
        }

        t_finish = clock();
        fclose(fp);

        printf("✔ File received from client successfully\n");
        printf("Server transfer time: %.4f seconds\n",
               (double)(t_finish - t_begin) / CLOCKS_PER_SEC);
    }

    else {
        printf("Invalid request received\n");
    }

    close(conn_fd);
    close(listen_fd);
    return 0;
}
