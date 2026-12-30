#include <stdio.h>
#include <sys/socket.h>

int main(void)
{
  // so i think i created a socket and check the file descriptor i need to check what should i do next with  proper idea tommrow.
  int sock = socket(AF_INET, SOCK_STREAM, 0); 
  printf("%d\n", sock);
  // Ipv4 socket is created.
  // if(socket(AF_INET, SOCK_STREAM, 0) != -1){
  //   printf("socket is created.\n");
  // }
 
  return 0;
}
