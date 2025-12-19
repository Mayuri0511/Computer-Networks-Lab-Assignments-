#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>

#define TARGET_IP "10.0.0.2"
#define PKT_SIZE  64

/* Calculate ICMP checksum */
unsigned short icmp_checksum(const void *data, int length) {
    const unsigned short *ptr = data;
    unsigned int sum = 0;

    while (length > 1) {
        sum += *ptr++;
        length -= 2;
    }

    if (length == 1) {
        sum += *(const unsigned char *)ptr;
    }

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);

    return (unsigned short)(~sum);
}

int main(void) {
    int raw_sock;
    char icmp_packet[PKT_SIZE];
    struct icmphdr *icmp_hdr;
    struct sockaddr_in target;

    /* Clear packet buffer */
    memset(icmp_packet, 0, sizeof(icmp_packet));

    /* Create RAW socket for ICMP */
    raw_sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (raw_sock < 0) {
        perror("Raw socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Target address setup */
    memset(&target, 0, sizeof(target));
    target.sin_family = AF_INET;
    inet_pton(AF_INET, TARGET_IP, &target.sin_addr);

    /* ICMP header construction */
    icmp_hdr = (struct icmphdr *)icmp_packet;
    icmp_hdr->type = ICMP_TIMESTAMP;
    icmp_hdr->code = 0;
    icmp_hdr->un.echo.id = htons(4321);
    icmp_hdr->un.echo.sequence = htons(1);
    icmp_hdr->checksum = 0;

    /* Compute checksum */
    icmp_hdr->checksum = icmp_checksum(icmp_packet, sizeof(icmp_packet));

    /* Send ICMP packet */
    sendto(raw_sock,
           icmp_packet,
           sizeof(icmp_packet),
           0,
           (struct sockaddr *)&target,
           sizeof(target));

    printf("✅ ICMP Timestamp request sent successfully\n");

    close(raw_sock);
    return 0;
}
