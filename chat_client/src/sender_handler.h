

#ifndef SENDER_HANDLER_H
#define SENDER_HANDLER_H

#include "chat_node.h"
#include "message.h"


// *********************************************
// * Symbolic constants
// *********************************************

// maximum length of one line of user input
#define INPUT_LENGTH 128


// *********************************************
// * Function prototype declarations
// *********************************************

// thread function of the sending thread
void* send_to_server(void* arg);

#endif
