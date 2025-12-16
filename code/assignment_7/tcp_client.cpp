// TCP CLIENT PROGRAM - Windows Compatible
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

int main()
{
  WSADATA wsaData;
  SOCKET ssfd;
  struct sockaddr_in address;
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

  // Setup server address
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = inet_addr("127.0.0.1");
  address.sin_port = htons(PORT);

  // Connect to server
  int result = connect(ssfd, (struct sockaddr *)&address, sizeof(address));
  if (result == SOCKET_ERROR)
  {
    printf("Server not found\n");
    printf("Error Code: %d\n", WSAGetLastError());
    closesocket(ssfd);
    WSACleanup();
    return 1;
  }
  printf("\nConnection successful\n");

  // Allocate message structures
  message *msg = (message *)malloc(sizeof(message));
  message *reply = (message *)malloc(sizeof(message));

  // Main client loop
  do
  {
    printf("\n\nSELECT Appropriate Option:\n");
    printf("1.\tAddition\n");
    printf("2.\tDisconnect And Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &msg->ch);
    printf("Your Choice: %d\n", msg->ch);

    switch (msg->ch)
    {
    case 1:
      printf("\nEnter First value: ");
      scanf("%f", &msg->input[0]);
      printf("Enter Second value: ");
      scanf("%f", &msg->input[1]);

      // Send message to server
      send(ssfd, (char *)msg, msgLen, 0);

      // Receive reply from server
      recv(ssfd, (char *)reply, msgLen, 0);

      printf("Output from server: %f\n", reply->output);
      break;
    case 2:
      printf("\nDisconnecting...\n");
      break;
    default:
      printf("Invalid Choice....Select Another\n");
      break;
    }
  } while (msg->ch != 2);

  // Cleanup
  free(msg);
  free(reply);
  closesocket(ssfd);
  WSACleanup();

  return 0;
}
