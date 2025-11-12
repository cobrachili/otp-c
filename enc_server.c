#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>


// Error function used for reporting issues
void error(const char *msg) {
 perror(msg);
 exit(1);
}

char map[28] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ "; 
// 0 -> 'A', 1 -> 'B', ... 25 -> 'Z', 26 -> ' '

char* encrypt(const char* message, const char* key) {
    size_t len = strlen(message);
    char* buffer3 = malloc(len + 1);  // +1 for null terminator
    if (!buffer3) {
        // handle malloc failure
        exit(1);
    }
    for (size_t i = 0; i < len; i++) {
        int modmsg = (message[i] == ' ') ? 26 : (message[i] - 'A');
        int modkey = (key[i] == ' ') ? 26 : (key[i] - 'A');
        // Now modmsg and modkey are in [0..26]
        
        int cipher = (modmsg - modkey + 27) % 27; 
        buffer3[i] = map[cipher];  // store an actual printable character
    }
    buffer3[len] = '\0'; // null terminator
    return buffer3;
}


// Set up the address struct for the server socket
void setupAddressStruct(struct sockaddr_in* address, int portNumber){

 // Clear out the address struct
 memset((char*) address, '\0', sizeof(*address));

 // The address should be network capable
 address->sin_family = AF_INET;
 // Store the port number
 address->sin_port = htons(portNumber);
 // Allow a client at any address to connect to this server
 address->sin_addr.s_addr = INADDR_ANY;
}

int main(int argc, char *argv[]){
 int connectionSocket, charsRead;
 
 struct sockaddr_in serverAddress, clientAddress;
 socklen_t sizeOfClientInfo = sizeof(clientAddress);

 // Check usage & args
 if (argc < 2) {
  fprintf(stderr,"USAGE: %s port\n", argv[0]);
  exit(1);
 }

 // Create the socket that will listen for connections
 int listenSocket = socket(AF_INET, SOCK_STREAM, 0);
 if (listenSocket < 0) {
  error("ERROR opening socket");
 }

 // Set up the address struct for the server socket
 setupAddressStruct(&serverAddress, atoi(argv[1]));

 // Associate the socket to the port
 if (bind(listenSocket,
          (struct sockaddr *)&serverAddress,
          sizeof(serverAddress)) < 0){
  error("ERROR on binding");
 }

 // Start listening for connections. Allow up to 5 connections to queue up
 listen(listenSocket, 5);

 // Accept a connection, blocking if one is not available until one connects
 while(1){
  // Accept the connection request which creates a connection socket
  connectionSocket = accept(listenSocket,
                            (struct sockaddr *)&clientAddress,
                            &sizeOfClientInfo);
  if (connectionSocket < 0){
   error("ERROR on accept");
  }

  printf("SERVER: Connected to client running at host %d port %d\n",
             ntohs(clientAddress.sin_addr.s_addr),
             ntohs(clientAddress.sin_port));

  // Get the message from the client and display it
  while (1) {
    char buffer[256];
    char buffer2[256];
    long pt_size;
    long kg_size;
    charsRead = recv(connectionSocket, &pt_size, sizeof(pt_size), 0);


  memset(buffer, '\0', 256);
  // Read the client's message from the socket
  charsRead = recv(connectionSocket, buffer, pt_size, 0);

  charsRead = recv(connectionSocket, &kg_size, sizeof(kg_size), 0);
  memset(buffer2, '\0', 256);
  // Read the client's message from the socket
  charsRead = recv(connectionSocket, buffer2, kg_size, 0);

  if (charsRead == 0) {
        break;
  }
  printf("SERVER: I received this from the client: \"%s\"\n", buffer);
  printf("SERVER: I received this from the client: \"%s\"\n", buffer2);
  
//   memset(buffer, '\0', 256);
//   // Read the client's message from the socket
//   charsRead = recv(connectionSocket, buffer, 255, 0);
  if (charsRead < 0){
   error("ERROR reading from socket");
  }
  // char* buffer3 = malloc(strlen(message) +1);

  char* enc = encrypt(buffer, buffer2);
//   printf("SERVER: I received this from the client: \"%s\"\n", buffer);

  // Send a Success message back to the client
  charsRead = send(connectionSocket,
          enc, strlen(enc), 0);
  if (charsRead < 0){
   error("ERROR writing to socket");
  }
}
  // Close the connection socket for this client
  close(connectionSocket);

 }
 // Close the listening socket
 close(listenSocket);
 return 0;
}
