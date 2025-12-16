// UDP CLIENT PROGRAM - Windows Compatible
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstdlib>

#pragma comment(lib, "ws2_32.lib")

#define PORT 6666

struct data {
    float x;
    float y;
};

int main() {
    WSADATA wsaData;
    SOCKET sock;
    struct sockaddr_in server_addr;
    int addr_len = sizeof(struct sockaddr);
    struct data sdata;
    float sum;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    memset(&(server_addr.sin_zero), 0, 8);

    printf("UDP Client ready. Server address: 127.0.0.1:%d\n", PORT);

    // Main client loop
    while (1) {
        printf("\nEnter First Value: ");
        scanf("%f", &sdata.x);
        printf("Enter Second Value: ");
        scanf("%f", &sdata.y);

        // Send data to server
        sendto(sock, (char*)&sdata, sizeof(struct data), 0,
               (struct sockaddr*)&server_addr, sizeof(struct sockaddr));

        // Receive result from server
        int bytes_received = recvfrom(sock, (char*)&sum, sizeof(sum), 0,
                                       (struct sockaddr*)&server_addr, &addr_len);
        
        if (bytes_received == SOCKET_ERROR) {
            printf("recvfrom failed: %d\n", WSAGetLastError());
            continue;
        }

        printf("Addition is %f\n", sum);
    }

    // Cleanup
    closesocket(sock);
    WSACleanup();

    return 0;
}
