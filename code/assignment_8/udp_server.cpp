// UDP SERVER PROGRAM - Windows Compatible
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
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(struct sockaddr);
    struct data gdata;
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
    server_addr.sin_addr.s_addr = INADDR_ANY;
    memset(&(server_addr.sin_zero), 0, 8);

    // Bind socket
    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(struct sockaddr)) == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    printf("\nUDP Server waiting for client on port %d\n", PORT);
    fflush(stdout);

    // Main server loop
    while (1) {
        // Receive data from client
        int bytes_received = recvfrom(sock, (char*)&gdata, sizeof(struct data), 0,
                                       (struct sockaddr*)&client_addr, &addr_len);
        
        if (bytes_received == SOCKET_ERROR) {
            printf("recvfrom failed: %d\n", WSAGetLastError());
            continue;
        }

        printf("\nFirst value is %f\n", gdata.x);
        printf("Second value is %f\n", gdata.y);
        
        sum = gdata.x + gdata.y;
        printf("Addition is %f\n", sum);
        fflush(stdout);

        // Send result back to client
        sendto(sock, (char*)&sum, sizeof(sum), 0,
               (struct sockaddr*)&client_addr, addr_len);
    }

    // Cleanup
    closesocket(sock);
    WSACleanup();

    return 0;
}
