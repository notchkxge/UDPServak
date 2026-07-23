#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define port 8080
#define maxLine 1024
#define handle_error(msg)                                                      \
  do {                                                                         \
    perror(msg);                                                               \
    exit(EXIT_FAILURE);                                                        \
  } while (0)

int main() {
  int socketfd = socket(AF_INET, SOCK_DGRAM, 0);

  if (socketfd == -1) {
    handle_error("socket");
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(socketfd, (const struct sockaddr *)&server_addr,
           sizeof(server_addr)) == -1) {
    handle_error("bind");
  }
  printf("Server is on, port used:%d\n", port);
  return 0;
}
