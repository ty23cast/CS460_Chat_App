
#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "chat_node.h"
#include "message.h"


// *********************************************
// * Function prototype declarations
// *********************************************

// thread function that handles one client request
void* talk_to_client(void* arg);

#endif
