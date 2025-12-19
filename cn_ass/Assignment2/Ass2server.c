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
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    /* Initialize fruits */
    struct Fruit fruits[MAX_FRUITS] = {
        {"Apple",  20, "Never"},
        {"Banana", 30, "Never"},
        {"Orange", 25, "Never"}
    };

    /* Client list */
    struct ClientInfo customers[MAX_CLIENTS];
    int customer_count = 0;

    /* Create socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind */
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    /* Listen */
    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("🍎 Fruit Store Server running on port %d...\n", SERVER_PORT);

    while (1) {
        /* Accept client */
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        char client_ip[20];
        strcpy(client_ip, inet_ntoa(client_addr.sin_addr));
        int client_port = ntohs(client_addr.sin_port);

        /* Store unique customer */
        int exists = 0;
        for (int i = 0; i < customer_count; i++) {
            if (strcmp(customers[i].ip, client_ip) == 0 &&
                customers[i].port == client_port) {
                exists = 1;
                break;
            }
        }

        if (!exists && customer_count < MAX_CLIENTS) {
            strcpy(customers[customer_count].ip, client_ip);
            customers[customer_count].port = client_port;
            customer_count++;
        }

        /* Receive request */
        memset(buffer, 0, BUF_SIZE);
        if (recv(client_fd, buffer, BUF_SIZE - 1, 0) <= 0) {
            close(client_fd);
            continue;
        }

        char fruit_name[20];
        int req_qty;
        sscanf(buffer, "%s %d", fruit_name, &req_qty);

        int found = 0;

        /* Process order */
        for (int i = 0; i < MAX_FRUITS; i++) {
            if (strcmp(fruits[i].name, fruit_name) == 0) {
                found = 1;

                if (fruits[i].quantity >= req_qty) {
                    fruits[i].quantity -= req_qty;

                    time_t now = time(NULL);
                    strcpy(fruits[i].last_sold, ctime(&now));

                    snprintf(buffer, BUF_SIZE,
                             "✅ Purchase Successful!\n"
                             "Remaining %s: %d\n"
                             "Last Sold: %s"
                             "Unique Customers: %d\n",
                             fruits[i].name,
                             fruits[i].quantity,
                             fruits[i].last_sold,
                             customer_count);
                } else {
                    snprintf(buffer, BUF_SIZE,
                             "❌ Insufficient Stock!\n"
                             "Available %s: %d\n"
                             "Unique Customers: %d\n",
                             fruits[i].name,
                             fruits[i].quantity,
                             customer_count);
                }
                break;
            }
        }

        if (!found) {
            snprintf(buffer, BUF_SIZE,
                     "❌ Fruit not found!\nUnique Customers: %d\n",
                     customer_count);
        }

        /* Send response */
        send(client_fd, buffer, strlen(buffer), 0);
        close(client_fd);

        /* Display customers */
        printf("\nCustomers who made transactions:\n");
        for (int i = 0; i < customer_count; i++) {
            printf("<%s, %d>\n", customers[i].ip, customers[i].port);
        }
        printf("-------------------------------\n");
    }

    close(server_fd);
    return 0;
}
