#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_IP   "10.0.0.1"
#define BUF_SIZE    1024

int main(void) {
    int udp_sock;
    struct sockaddr_in srv_addr;
    socklen_t srv_len = sizeof(srv_addr);
    char msg[BUF_SIZE];
    int sequence_no = 1;

    char operation[10];
    double x = 0.0, y = 0.0;

    /* Create UDP socket */
    udp_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_sock < 0) {
        perror("UDP socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Server address setup */
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &srv_addr.sin_addr);

    /* Read operation */
    printf("Enter operation [sin | cos | + | - | * | / | inv]: ");
    scanf("%9s", operation);

    /* Read first operand */
    printf("Enter first value: ");
    scanf("%lf", &x);

    /* Read second operand only if needed */
    if (strcmp(operation, "sin") &&
        strcmp(operation, "cos") &&
        strcmp(operation, "inv")) {

        printf("Enter second value: ");
        scanf("%lf", &y);
    }

    /* Prepare message */
    snprintf(msg, BUF_SIZE, "%d %s %.4lf %.4lf",
             sequence_no, operation, x, y);

    sequence_no++;

    /* Send request */
    sendto(udp_sock, msg, strlen(msg), 0,
           (struct sockaddr *)&srv_addr, srv_len);

    /* Receive response */
    memset(msg, 0, BUF_SIZE);
    recvfrom(udp_sock, msg, BUF_SIZE - 1, 0,
             (struct sockaddr *)&srv_addr, &srv_len);

    printf("Result from server: %s\n", msg);

    close(udp_sock);
    return 0;
}
