# Computer Networks Lab — Exercises & Screenshots

## Assignment 1

- **Exercise:** Write TCP client and server socket programs where the client sends "Hi" and the server replies "Hello".
- **Screenshots:**
  - ![Ass1server](Assignment1/Ass1server.png)
   ![Ass1server](Assignment1/Ass1client.png)

---

## Assignment 2

- **Exercise:** Implement a TCP client-server system where the server maintains fruit inventory records, clients purchase fruits one at a time, the stock is updated, regret messages are sent when stock is insufficient, past customers are listed, and the count of unique customers is displayed after each transaction.
- **Screenshots:**
  - ![Ass2client](Assignment2/Ass2client.png)
  - ![Ass2server](Assignment2/Ass2server.png)

---

## Assignment 3

- **Exercise:** Reimplement Assignment 2 using UDP sockets.
- **Screenshots:**
  - ![ass3client](Assignment3/ass3client.png)
  - ![ass3server](Assignment3/ass3server.png)

---

## Assignment 4

- **Exercise:** Install Wireshark in a VM, capture a ping exchange, draw a time diagram of the protocol events, and list the L2, L3, and L4 header fields visible in the capture.
- **Screenshots:**
  - ![l2-header](Assignment4/l2-header.png)
  - ![l3-header](Assignment4/l3-header.png)
  - ![l4-header](Assignment4/l4-header.png)
  - ![Ass4capture](Assignment4/Ass4capture.png)
  - ![Ass4time](Assignment4/Ass4time.png)
  - ![Ass4bargraph](Assignment4/Ass4bargraph.png)

---

## Assignment 5

- **Exercise:** Learn and use as many packet generation tools as possible (for example iperf, D-ITG) in Mininet.
- **Screenshots:**
  - ![ditg](Assignment5/ditg.png)
  - ![iperf_tcp](Assignment5/iperf_tcp.png)
  - ![iperf_udp](Assignment5/iperf_udp.png)

---

## Assignment 6

- **Exercise:** Develop a simple C-based network simulator that listens on the Ethernet interface and analyzes TCP traffic.
- **Screenshots:**
  - ![Ass6](Assignment6/Ass6.png)
  - ![Ass6_2](Assignment6/Ass6_2.png)

---

## Assignment 7

- **Exercise:** Build UDP client and server programs where the client sends a scientific calculator expression (for example sin(x), x+y, inverse) and the server responds with the evaluated result, while verifying packet loss with Wireshark.
- **Screenshots:**
  - ![Ass7](Assignment7/Ass7.png)

---

## Assignment 8

- **Exercise:** Implement a multithreaded TCP chat server in C that relays real-time messages between clients and maintains timestamped logs.
- **Screenshots:**
  - ![Ass8client](Assignment8/Ass8client.png)
  - ![Ass8server](Assignment8/Ass8server.png)

---

## Assignment 9

- **Exercise:** Create TCP client and server programs that support uploading and downloading files between hosts and report the transfer time for both directions.
- **Screenshots:**
  - ![Ass9output](Assignment9/Ass9output.png)

---

## Assignment 10

- **Exercise:** Write two C programs using raw sockets: one crafts a TCP packet whose payload contains your roll number and another sends ICMP timestamp messages toward a target IP.
- **Screenshots:**
 - ![Ass10output](Assignment10/Ass10icmp.png)
 - ![Ass10output](Assignment10/ass10tcp.png)

---

## Assignment 13

- **Exercise:** Create a seven-switch binary tree topology in Mininet, capture packets at the root switch, write a C program to extract headers, draw a time diagram for ping traffic, and list the L2, L3, and L4 protocols observed.
- **Screenshots:**
  - ![Ass13ok2](Assignment13/Ass13ok2.png)
  - ![Ass13ok2](Assignment13/Ass13ok.png)

---