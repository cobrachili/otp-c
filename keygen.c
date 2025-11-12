#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>




int main(int argc, char *argv[]){
 int key = atoi(argv[1]);
 char* buffer = malloc(key + 1); 
 char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ ";
 int charsize = strlen(charset);
//  printf("%d", charsize);
 srand(time(NULL));
 for (int i = 0; i < key; i++)
    buffer[i] = charset[rand() % charsize];


 printf("%s\n", buffer);
 return 0;
}