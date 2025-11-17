#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <stdlib.h> 
#include <string.h>
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
  
#define PORT 9001
#define MAX_COMMAND_LINE_LEN 1024

//reads a line of input from stdin, ensures its not empty
//and removes the trailing newline character
char* getCommandLine(char *command_line){

	do{ 

            // Read input from stdin and store it in command_line. If there's an
            // error, exit immediately. (If you want to learn more about this line,
            // you can Google "man fgets")
        
            if ((fgets(command_line, MAX_COMMAND_LINE_LEN, stdin) == NULL) && ferror(stdin)) {
                fprintf(stderr, "fgets error");
                exit(0);
            }
 
        }while(command_line[0] == 0x0A);  // while just ENTER pressed
        //remove trailing newline
        command_line[strlen(command_line) - 1] = '\0';
				return command_line;
}

int main(int argc, char const* argv[]) 
{   
  //create a TCP socket
    int sockID = socket(AF_INET, SOCK_STREAM, 0); 
    //for parsing commands 
    char  *token, *cp;
    //stores user input
    char buf[MAX_COMMAND_LINE_LEN];
    //stores server response
		char responeData[MAX_COMMAND_LINE_LEN];

    //server address structure
    struct sockaddr_in servAddr; 
  
    servAddr.sin_family = AF_INET; 
    //convert port number to network byte order
    servAddr.sin_port 
        = htons(PORT); // use some unused port number 
    //connect to local host 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
    //connect to server
    int connectStatus 
        = connect(sockID, (struct sockaddr*)&servAddr, 
                  sizeof(servAddr)); 
  
    if (connectStatus == -1) { 
        printf("Error...\n"); 
    } 
    else { 
      //main client loop: read command, send to server, receive response
			while(1) {
			  printf("Enter Command (or menu): ");
        //read input from user
        getCommandLine(buf);

				send(sockID, buf, strlen(buf), 0);  // send command and args to server
        //tokenize command to handle special client side commands 
				cp = buf;
        token = strtok(cp, " ");

        //exit the client program
				if(strcmp(token,"exit") == 0){
					exit(1);
				}
        //print client side help menu
				else if(strcmp(token,"menu") == 0){
					printf("COMMANDS:\n---------\n1. print\n2. get_length\n3. add_back <value>\n4. add_front <value>\n5. add_position <index> <value>\n6. remove_back\n7. remove_front\n8. remove_position <index>\n9. get <index>\n10. exit\n");
				}
        //recieve server response
        recv(sockID, responeData, sizeof(responeData), 0); // receive response from server

        //print the server's response
        printf("\nSERVER RESPONSE: %s\n", responeData); 
        //clear input buffer for next command 
				memset(buf, '\0', MAX_COMMAND_LINE_LEN);
			}
    } 
 
    return 0; 
}
