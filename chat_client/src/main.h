//
//  main.h - chat CLIENT
//
//  main() reads the client's properties and starts two threads:
//    - the SENDER thread   (sender_handler.c):   reads user commands from
//                                                the keyboard and sends
//                                                events to the server
//    - the RECEIVER thread (receiver_handler.c): listens on the client's
//                                                own port for events the
//                                                server delivers
//  Both threads get the same Properties list. main() then waits for the
//  receiver thread with pthread_join().
//

#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "properties.h"
#include "chat_node.h"
#include "message.h"
#include "sender_handler.h"
#include "receiver_handler.h"


// *********************************************
// * Symbolic constants
// *********************************************

// properties file used if none is given on the command line
#define DEFAULT_PROPERTIES_FILE "client.properties"

// keys in the properties file
#define PROPERTY_SERVER_IP   "SERVER_IP"     // IP of the chat server
#define PROPERTY_SERVER_PORT "SERVER_PORT"   // port of the chat server
#define PROPERTY_MY_IP       "MY_IP"         // this client's IP
#define PROPERTY_MY_PORT     "MY_PORT"       // port the receiver listens on
#define PROPERTY_MY_NAME     "MY_NAME"       // this client's logical name
                                             // (one word, max 15 chars)

#endif /* MAIN_H */
