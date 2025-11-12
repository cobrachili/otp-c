#include <netdb.h>      // gethostbyname()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h> // send(),recv()
#include <sys/types.h>  // ssize_t
#include <unistd.h>
#include <fcntl.h> 

/**
* Client code
* 1. Create a socket and connect to the server specified in the command arguments.
* 2. Prompt the user for input and send that input as a message to the server.
* 3. Print the message received from the server and exit the program.
*/

// Error function used for reporting issues
void error(const char *msg) { 
  perror(msg); 
  exit(0); 
} 

// Set up the address struct
void setupAddressStruct(struct sockaddr_in* address, 
                        int portNumber, 
                        char* hostname){
 
  // Clear out the address struct
  memset((char*) address, '\0', sizeof(*address)); 

  // The address should be network capable
  address->sin_family = AF_INET;
  // Store the port number
  address->sin_port = htons(portNumber);

  // Get the DNS entry for this host name
  struct hostent* hostInfo = gethostbyname(hostname); 
  if (hostInfo == NULL) { 
    fprintf(stderr, "CLIENT: ERROR, no such host\n"); 
    exit(0); 
  }
  // Copy the first IP address from the DNS entry to sin_addr.s_addr
  memcpy((char*) &address->sin_addr.s_addr, 
        hostInfo->h_addr_list[0],
        hostInfo->h_length);
}

int main(int argc, char *argv[]) {
  int socketFD, charsWritten, charsRead;
  int fd;
  struct sockaddr_in serverAddress;
  // char buffer[256];
  // Check usage & args
  if (argc < 3) { 
    fprintf(stderr,"USAGE: %s hostname port\n", argv[0]); 
    exit(0); 
  } 

  // Create a socket
  socketFD = socket(AF_INET, SOCK_STREAM, 0); 
  if (socketFD < 0){
    error("CLIENT: ERROR opening socket");
  }

   // Set up the server address struct
  setupAddressStruct(&serverAddress, atoi(argv[4]), argv[3]);

  // Connect to server
  if (connect(socketFD, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0){
    error("CLIENT: ERROR connecting");
  }



  fd = open(argv[1], O_RDONLY);

  off_t pt_size = lseek(fd, 0, SEEK_END);
  lseek(fd, 0, SEEK_SET);
  // printf("%ld\n", pt_size);

  send(socketFD, &pt_size, sizeof(pt_size), 0);


  char buffer[256];
    ssize_t bytesRead;

    while ((bytesRead = read(fd, buffer, sizeof(buffer))) > 0) {
      ssize_t totalbytes = 0; 
        while (totalbytes < bytesRead) {
          ssize_t bytesSent = send(socketFD, buffer + totalbytes, bytesRead - totalbytes, 0);
          totalbytes += bytesSent;
    }
  }
    close(fd);

  // send(socketFD, delim, sizeof(delim), 0);

    fd = open(argv[2], O_RDONLY); 

    off_t kg_size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);
    // printf("%ld\n", pt_size);
  
    send(socketFD, &kg_size, sizeof(pt_size), 0);
    char buffer2[256];
    ssize_t bytesRead2;

    while ((bytesRead2 = read(fd, buffer2, sizeof(buffer2))) > 0) {
      ssize_t totalbytes2 = 0; 
        while (totalbytes2 < bytesRead2) {
          ssize_t bytesSent2 = send(socketFD, buffer2 + totalbytes2, bytesRead2 - totalbytes2, 0);
          totalbytes2 += bytesSent2;
    }
  }
    close(fd);
  // Send message to server
  // Write to the server
  // charsWritten = send(socketFD, fd, fd, 0); 
  // if (charsWritten < 0){
  //   error("CLIENT: ERROR writing to socket");
  // }
  // if (charsWritten < strlen(buffer)){
  //   printf("CLIENT: WARNING: Not all data written to socket!\n");
  // }

  // Get return message from server
  // Clear out the buffer again for reuse
  memset(buffer, '\0', sizeof(buffer));
  // Read data from the socket, leaving \0 at end
  charsRead = recv(socketFD, buffer, sizeof(buffer) - 1, 0); 
  if (charsRead < 0){
    error("CLIENT: ERROR reading from socket");
  }
  printf("CLIENT: I received this from the server: \"%s\"\n", buffer);

  // Close the socket
  close(socketFD); 
  return 0;
}
