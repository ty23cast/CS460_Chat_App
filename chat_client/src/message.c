
#define DBG
#include "dbg.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "message.h"


Message* message_new(unsigned char type, ChatNode* chat_node, char* note)
{
    // TODO... 
    return NULL;
}


bool message_send(int socket, Message* message)
{
    // TODO... 
    return false;
}


bool message_receive(int socket, Message* message)
{
    // TODO...
    return false;
}


bool message_send_to_address(unsigned int ip, unsigned short int port, Message* message)
{
    // TODO...
    return false;
}
