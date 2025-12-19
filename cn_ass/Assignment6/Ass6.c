#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>

#define BUF_SIZE 65536

int main() {
    int sockfd;
    unsigned char buffer[BUF_SIZE];
    struct sockaddr saddr;
    socklen_t saddr_len = sizeof(saddr);

    /* Create RAW socket */
    sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("Raw socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("📡 TCP Packet Analyzer Started...\n");
    printf("Press Ctrl+C to stop\n");

    while (1) {
        /* Receive packet */
        int data_size = recvfrom(sockfd, buffer, BUF_SIZE, 0,
                                 &saddr, &saddr_len);
        if (data_size < 0) {
            perror("recvfrom failed");
            break;
        }

        /* Ethernet header */
        struct ethhdr *eth = (struct ethhdr *)buffer;

        /* Check for IP packet */
        if (ntohs(eth->h_proto) != ETH_P_IP)
            continue;

        /* IP header */
        struct iphdr *ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));

        /* Check for TCP protocol */
        if (ip->protocol != IPPROTO_TCP)
            continue;

        /* TCP header */
        struct tcphdr *tcp = (struct tcphdr *)(buffer +
                            sizeof(struct ethhdr) + ip->ihl * 4);

        struct sockaddr_in src, dest;
        memset(&src, 0, sizeof(src));
        memset(&dest, 0, sizeof(dest));

        src.sin_addr.s_addr  = ip->saddr;
        dest.sin_addr.s_addr = ip->daddr;

        printf("\n========== TCP PACKET ==========\n");
        printf("Source IP        : %s\n", inet_ntoa(src.sin_addr));
        printf("Destination IP   : %s\n", inet_ntoa(dest.sin_addr));
        printf("Source Port      : %u\n", ntohs(tcp->source));
        printf("Destination Port : %u\n", ntohs(tcp->dest));
        printf("Sequence Number  : %u\n", ntohl(tcp->seq));
        printf("Acknowledgment # : %u\n", ntohl(tcp->ack_seq));

        printf("Flags            : ");
        if (tcp->syn) printf("SYN ");
        if (tcp->ack) printf("ACK ");
        if (tcp->fin) printf("FIN ");
        if (tcp->rst) printf("RST ");
        if (tcp->psh) printf("PSH ");
        if (tcp->urg) printf("URG ");
        printf("\n");

        printf("================================\n");
    }

    close(sockfd);
    return 0;
}
