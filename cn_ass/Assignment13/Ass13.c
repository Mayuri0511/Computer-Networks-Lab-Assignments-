#include <pcap.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <net/ethernet.h>

/* Callback function for packet processing */
void analyze_packet(u_char *user,
                    const struct pcap_pkthdr *pkt_hdr,
                    const u_char *pkt_data) {

    struct ethhdr *eth_hdr = (struct ethhdr *)pkt_data;

    printf("\nTimestamp: %ld.%06ld\n",
           pkt_hdr->ts.tv_sec,
           pkt_hdr->ts.tv_usec);

    printf("Layer 2: Ethernet\n");

    /* Check for IP packet */
    if (ntohs(eth_hdr->h_proto) == ETH_P_IP) {

        struct iphdr *ip_hdr =
            (struct iphdr *)(pkt_data + sizeof(struct ethhdr));

        printf("Layer 3: IPv4\n");

        /* Check for ICMP */
        if (ip_hdr->protocol == IPPROTO_ICMP) {
            printf("Layer 4: ICMP\n");
        } else {
            printf("Layer 4: Other (Protocol Number %d)\n",
                   ip_hdr->protocol);
        }
    } else {
        printf("Non-IP Ethernet frame\n");
    }
}

int main(void) {
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *pcap_handle;

    /* Open pcap file in offline mode */
    pcap_handle = pcap_open_offline("ping_capture.pcap", error_buffer);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Failed to open pcap file: %s\n", error_buffer);
        return 1;
    }

    printf("📁 Reading packets from ping_capture.pcap\n");

    /* Process first 10 packets */
    pcap_loop(pcap_handle, 10, analyze_packet, NULL);

    pcap_close(pcap_handle);
    return 0;
}
