
#ifndef MESSAGE_H
#define MESSAGE_H

#include <stdbool.h>

#include "chat_node.h"


// *********************************************
// * Symbolic constants
// *********************************************

#define JOIN          1     // register the sending client as a participant
#define LEAVE         2     // unregister the sending client
#define NOTE          3     // a note to forward to all other participants
#define SHUTDOWN_ALL  4     // shut down every client and the server


#define JOINING       5     // chat_node has joined the chat
#define LEFT          6     // chat_node has left the chat
#define SHUTDOWN      7     // the chat is shutting down, terminate

// maximum length of a note, including '\0'
#define NOTE_LENGTH 64


// *********************************************
// * Data type declarations
// *********************************************

// a note is a fixed size
typedef char Note[NOTE_LENGTH];

// Message is one event
typedef struct message_struct
{
    unsigned char type;       
    ChatNode chat_node; 
    Note note;
} Message;


// *********************************************
// * Function prototype declarations
// *********************************************

// create a new message, chat_node and note may be NULL
Message* message_new (unsigned char type, ChatNode* chat_node, char* note);

// send one message over an already connected socket
bool message_send (int socket, Message* message);

// receive one message from an already connected socket into *message
bool message_receive (int socket, Message* message);

// open a connection, send one message, and close the connection again
bool message_send_to_address (unsigned int ip, unsigned short int port, Message* message);

#endif
