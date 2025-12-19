#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUF_SIZE 1024

int main(void) {
    int udp_socket;
    struct sockaddr_in srv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    char recv_buf[BUF_SIZE];

    int req_id;
    char op_code[10];
    double val1 = 0.0, val2 = 0.0, answer = 0.0;

    /* Create UDP socket */
    udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Server configuration */
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(SERVER_PORT);
    srv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(udp_socket, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("Bind failed");
        close(udp_socket);
        exit(EXIT_FAILURE);
    }

    printf("📐 UDP Scientific Calculator Server started on port %d...\n", SERVER_PORT);

    while (1) {
        /* Receive request */
        memset(recv_buf, 0, BUF_SIZE);
        recvfrom(udp_socket, recv_buf, BUF_SIZE - 1, 0,
                 (struct sockaddr *)&cli_addr, &cli_len);

        /* Extract request data */
        sscanf(recv_buf, "%d %s %lf %lf",
               &req_id, op_code, &val1, &val2);

        /* Perform computation */
        if (!strcmp(op_code, "sin")) {
            answer = sin(val1);
        } else if (!strcmp(op_code, "cos")) {
            answer = cos(val1);
        } else if (!strcmp(op_code, "+")) {
            answer = val1 + val2;
        } else if (!strcmp(op_code, "-")) {
            answer = val1 - val2;
        } else if (!strcmp(op_code, "*")) {
            answer = val1 * val2;
        } else if (!strcmp(op_code, "/")) {
            answer = (val2 != 0.0) ? (val1 / val2) : 0.0;
        } else if (!strcmp(op_code, "inv")) {
            answer = (val1 != 0.0) ? (1.0 / val1) : 0.0;
        } else {
            answer = 0.0;
        }

        /* Prepare response */
        snprintf(recv_buf, BUF_SIZE,
                 "RequestID=%d | Output=%.6lf",
                 req_id, answer);

        /* Send response */
        sendto(udp_socket, recv_buf, strlen(recv_buf), 0,
               (struct sockaddr *)&cli_addr, cli_len);
    }

    close(udp_socket);
    return 0;
}
