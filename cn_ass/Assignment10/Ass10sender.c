#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define TARGET_IP   "10.0.0.2"
#define TARGET_PORT 8080
#define SRC_IP      "10.0.0.1"

/* Internet checksum calculation */
unsigned short compute_checksum(unsigned short *buf, int len) {
    unsigned long total = 0;

    while (len > 1) {
        total += *buf++;
        len -= 2;
    }

    if (len == 1) {
        total += *((unsigned char *)buf);
    }

    total = (total >> 16) + (total & 0xFFFF);
    total += (total >> 16);

    return (unsigned short)(~total);
}

int main(void) {
    int raw_fd;
    char send_buf[4096];
    memset(send_buf, 0, sizeof(send_buf));

    /* Header pointers */
    struct iphdr  *ip_hdr  = (struct iphdr *)send_buf;
    struct tcphdr *tcp_hdr = (struct tcphdr *)(send_buf + sizeof(struct iphdr));
    char *data = send_buf + sizeof(struct iphdr) + sizeof(struct tcphdr);

    /* Payload */
    strcpy(data, "ROLL_NO: CSM24001");

    /* Create RAW socket */
    raw_fd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (raw_fd < 0) {
        perror("Raw socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Destination address */
    struct sockaddr_in target;
    memset(&target, 0, sizeof(target));
    target.sin_family = AF_INET;
    target.sin_port   = htons(TARGET_PORT);
    inet_pton(AF_INET, TARGET_IP, &target.sin_addr);

    /* IP header setup */
    ip_hdr->version  = 4;
    ip_hdr->ihl      = 5;
    ip_hdr->tos      = 0;
    ip_hdr->tot_len  = htons(sizeof(struct iphdr) +
                              sizeof(struct tcphdr) +
                              strlen(data));
    ip_hdr->id       = htons(54321);
    ip_hdr->ttl      = 64;
    ip_hdr->protocol = IPPROTO_TCP;
    ip_hdr->saddr    = inet_addr(SRC_IP);
    ip_hdr->daddr    = target.sin_addr.s_addr;
    ip_hdr->check    = compute_checksum((unsigned short *)ip_hdr,
                                         sizeof(struct iphdr));

    /* TCP header setup */
    tcp_hdr->source  = htons(44444);
    tcp_hdr->dest    = htons(TARGET_PORT);
    tcp_hdr->seq     = htonl(1000);
    tcp_hdr->ack_seq = 0;
    tcp_hdr->doff    = 5;
    tcp_hdr->syn     = 1;
    tcp_hdr->window  = htons(65535);
    tcp_hdr->check   = 0;  // Kernel can fill or left unchecked
    tcp_hdr->urg_ptr = 0;

    /* Send packet */
    sendto(raw_fd, send_buf,
           sizeof(struct iphdr) + sizeof(struct tcphdr) + strlen(data),
           0,
           (struct sockaddr *)&target,
           sizeof(target));

    printf("✅ RAW TCP packet sent with roll number payload\n");

    close(raw_fd);
    return 0;
}
