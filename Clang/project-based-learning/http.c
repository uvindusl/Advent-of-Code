#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
  int socketfd, s, newfd;
  int bind_result;
  struct addrinfo hints, *res;
  struct sockaddr_storage peer_addr;
  socklen_t addr_size;
  char *msg = "Hey from web server...";
  int len, bytes_send;
  int yes =1;
  char *status_line = "HTTP/1.1 200 OK\r\n";
  char *header = "Content-Type: text/html\r\n\r\n";
  char *html = "<html><body><h1>HI FROM C WEB SERVER</h1></body></html>\r\n";
  int recive_result;
  char buffer[1000];

  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = 0;
  hints.ai_flags = AI_PASSIVE;

  // translate the human readable hostname and server name into binary
  // to use in connect() and bind()
  s = getaddrinfo(NULL, "8080", &hints, &res);
  if (s != 0) {
    printf("getaddrinfo: %s\n", gai_strerror(s));
    exit(-1);
  }

  // create a socket
  socketfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
  if (socketfd < 0) {
    perror("Socket Error");
    exit(-1);
  }

  // no idea what this does. how ever this will remove that address already in use error.
  if (setsockopt(socketfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) == -1) {
    perror("setsockopt");
    exit(1);
  }

  bind_result = bind(socketfd, res->ai_addr, res->ai_addrlen);

  if (bind_result < 0) {
    perror("Bind Error");
    exit(-1);
  }
  listen(socketfd, 10);
 
  // this will frees the memory that was allocated for the dynamically allocated linked list res.
  freeaddrinfo(res);

  printf("Server is listening...\n");

  while (1) {
    addr_size = sizeof peer_addr;
    newfd = accept(socketfd, (struct sockaddr *)&peer_addr, &addr_size);

    recive_result = recv(newfd, buffer, sizeof(buffer) / sizeof(char), 0);
    if (strncmp("GET", buffer, 3) == 0) {
      printf("New GET request\n");
    }

    // if new get request came send a html 200 status code and html code.

    bytes_send = send(newfd, status_line, strlen(status_line), 0);
    printf("bytes send %d\n", bytes_send);
    bytes_send = send(newfd, header, strlen(header), 0);
    printf("bytes send %d\n", bytes_send);
    bytes_send = send(newfd, html, strlen(html), 0);
    printf("bytes send %d\n", bytes_send);

    // close the connection.
    close(newfd);
  }
}
