
#ifndef RECEIVER_HANDLER_H
#define RECEIVER_HANDLER_H

#include "chat_node.h"
#include "message.h"


// *********************************************
// * Symbolic constants
// *********************************************

// maximum number of pending connections in queue
#define NUM_CONNECTIONS 10


// *********************************************
// * Function prototype declarations
// *********************************************

// thread function of the receiving thread, contains the server loop
void* receive_from_server(void* arg);

// thread function executed once the server connects
void* connection_to_server(void* arg);

#endif
