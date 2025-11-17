#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include "list.h"
#define PORT 9001
#define ACK "ACK"
  
int main(int argc, char const* argv[]) 
{ 
  
	  int n, val, idx;
    // create server socket similar to what was done in 
    // client program 
    int servSockD = socket(AF_INET, SOCK_STREAM, 0); 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  
	  // list
		list_t *mylist;


    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    int clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list

    //continously recieves commands from the client 
    //performs the linked list operations, and sends a response
    while(1){
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
				buf[n] = '\0';

        if(n > 0){
          //tokenize command 
            token = strtok(buf, " ");

            //handle commands 
						if(strcmp(token,"exit") == 0){
              //free list memory
							  list_free(mylist);
							  exit(1);
						}
						else if(strcmp(token,"get_length") == 0){
								// Make a Call
                //return list length
								val = list_length(mylist);
								sprintf(sbuf,"%s%d", "Length = ", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
								val = atoi(token);
								// Make a Call
								sprintf(sbuf,"%s%d", ACK, val);
                //add value to the front 
								list_add_to_front(mylist,val);
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " ");
								idx = atoi(token);
								// Make a Call
								val = list_remove_at_index(mylist,idx);
								sprintf(sbuf,"%s%d", ACK, val);
						}
						else if(strcmp(token,"print") == 0){
							  sprintf(sbuf,"%s", listToString(mylist));
						}
						// ADD THE OTHER OPERATIONS
            else if(strcmp(token,"add_back")==0){
              token = strtok(NULL,"");
              val = atoi(token);
              //add value to the back
              list_add_to_back(mylist,val);
              sprintf(sbuf,"%s%d", ACK, val);
            }
            else if(strcmp(token,"add_position")==0){
              token = strtok(NULL," ");
              idx = atoi(token);
              token = strtok(NULL," ");
              val = atoi(token);
              //value insert to index
              list_add_at_index(mylist,val,idx);
              sprintf(sbuf,"%s %d %d",ACK,val,idx);
            }
            else if(strcmp(token,"remove_back")==0){
              val = list_remove_from_back(mylist);
              sprintf(sbuf,"%s %d",ACK, val);
            }
            else if(strcmp(token,"remove_front")==0){
              val=list_remove_from_front(mylist);
              sprintf(sbuf,"%s %d",ACK,val);
            }
            else if(strcmp(token,"remove_position")==0){
              token = strtok(NULL," ");
              idx = atoi(token);
              val = list_remove_at_index(mylist,idx);
              sprintf(sbuf,"%s Removed value: %d at index %d",ACK,val,idx);
            }
            else if(strcmp(token,"get")==0){
              token = strtok(NULL, " ");
              idx = atoi(token);
              val = list_get_elem_at(mylist,idx);
              sprintf(sbuf,"Index: %d %d",idx,val);
            }
            else{
              sprintf(sbuf,"Please enter a correct command");
            }


                // send's messages to client socket 
            send(clientSocket, sbuf, sizeof(sbuf), 0);
            memset(buf, '\0', 1024);
        }
				memset(buf, '\0', 1024);
    }
    //close client and server sockets 
    close(clientSocket);
    close(servSockD);
  
    return 0; 
}
