// TCP SERVER PROGRAM - Windows Compatible
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstdlib>

#pragma comment(lib, "ws2_32.lib")

#define MAX 30
#define PORT 9734

typedef struct message
{
  float input[2];
  float output;
  int ch;
} message;

float addition(float a, float b)
{
  return a + b;
}

int main()
{
  WSADATA wsaData;
  SOCKET ssfd, ccfd;
  struct sockaddr_in serveraddr, clientaddr;
  int clientlen = sizeof(clientaddr);
  int msgLen = sizeof(message);

  // Initialize Winsock
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
  {
    printf("WSAStartup failed\n");
    return 1;
  }

  // Create socket
  ssfd = socket(AF_INET, SOCK_STREAM, 0);
  if (ssfd == INVALID_SOCKET)
  {
    printf("Socket creation failed: %d\n", WSAGetLastError());
    WSACleanup();
    return 1;
  }

  printf("\nWaiting for connection\nSSFD Value: %lld\n", (long long)ssfd);

  // Setup server address
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serveraddr.sin_port = htons(PORT);

  // Bind socket
  if (bind(ssfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == SOCKET_ERROR)
  {
    printf("Bind failed: %d\n", WSAGetLastError());
    closesocket(ssfd);
    WSACleanup();
    return 1;
  }
  printf("\nBound to socket successfully");

  // Listen for connections
  if (listen(ssfd, 5) == SOCKET_ERROR)
  {
    printf("Listen failed: %d\n", WSAGetLastError());
    closesocket(ssfd);
    WSACleanup();
    return 1;
  }
  printf("\nListening on port %d...\n", PORT);

  // Accept client connection
  ccfd = accept(ssfd, (struct sockaddr *)&clientaddr, &clientlen);
  if (ccfd == INVALID_SOCKET)
  {
    printf("Accept failed: %d\n", WSAGetLastError());
    closesocket(ssfd);
    WSACleanup();
    return 1;
  }
  printf("\nConnection accepted successfully\n");

  // Allocate message structures
  message *msg = (message *)malloc(sizeof(message));
  message *reply = (message *)malloc(sizeof(message));

  // Main server loop
  while (1)
  {
    int bytesRead = recv(ccfd, (char *)reply, msgLen, 0);
    if (bytesRead <= 0)
    {
      printf("\nClient disconnected\n");
      break;
    }

    switch (reply->ch)
    {
    case 1:
      printf("First Value is %f\n", reply->input[0]);
      printf("Second Value is %f\n", reply->input[1]);
      reply->output = addition(reply->input[0], reply->input[1]);
      printf("Addition is %f\n", reply->output);
      fflush(stdout);
      send(ccfd, (char *)reply, msgLen, 0);
      break;
    case 2:
      printf("\nClient requested disconnect\n");
      break;
    default:
      printf("Unknown operation requested\n");
      break;
    }
  }

  // Cleanup
  free(msg);
  free(reply);
  closesocket(ccfd);
  closesocket(ssfd);
  WSACleanup();

  return 0;
}
