#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    char command[20], filename[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("10.0.0.1");

    connect(sockfd, (struct sockaddr *)&server, sizeof(server));

    printf("Enter command (DOWNLOAD/UPLOAD) and filename: ");
    scanf("%s %s", command, filename);

    sprintf(buffer, "%s %s", command, filename);
    send(sockfd, buffer, strlen(buffer), 0);

    FILE *fp;
    clock_t start, end;

    if (strcmp(command, "DOWNLOAD") == 0) {
        fp = fopen(filename, "wb");
        start = clock();

        int bytes;
        while ((bytes = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            fwrite(buffer, 1, bytes, fp);
            if (bytes < BUFFER_SIZE) break;
        }

        end = clock();
        fclose(fp);

        printf("Download completed.\n");
        printf("Client Transfer Time: %.4f seconds\n",
               (double)(end - start) / CLOCKS_PER_SEC);
    }

    else if (strcmp(command, "UPLOAD") == 0) {
        fp = fopen(filename, "rb");
        start = clock();

        while ((fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
            send(sockfd, buffer, BUFFER_SIZE, 0);
        }

        end = clock();
        fclose(fp);

        printf("Upload completed.\n");
        printf("Client Transfer Time: %.4f seconds\n",
               (double)(end - start) / CLOCKS_PER_SEC);
    }

    close(sockfd);
    return 0;
}

