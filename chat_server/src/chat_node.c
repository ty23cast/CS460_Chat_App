
#define DBG
#include "dbg.h"

#include <stdlib.h>
#include <string.h>

#include "chat_node.h"


ChatNode* chat_node_new(unsigned int ip, unsigned short int port, char* name)
{
    // TODO...
    return NULL;
}

ChatNodes* chat_nodes_new(void)
{
    // TODO... 

    return NULL;
}


void chat_nodes_add_node(ChatNodes* chat_nodes, ChatNode* chat_node)
{

    // TODO...
}


bool chat_nodes_remove_node(ChatNodes* chat_nodes, ChatNode* chat_node)
{
    // TODO... 
    return false;
}


bool chat_node_equal(ChatNode* chat_node_1, ChatNode* chat_node_2)
{
    // TODO...
    return false;
}
