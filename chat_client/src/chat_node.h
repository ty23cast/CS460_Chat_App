
#ifndef CHAT_NODE_H
#define CHAT_NODE_H

#include <stdbool.h>


// *********************************************
// * Symbolic constants
// *********************************************

// maximum length of a logical name, this includes '\0'
#define NAME_LENGTH 16


// *********************************************
// * Data types declarations
// *********************************************

// ChatNode identifies a participant
typedef struct chat_node_struct
{
    unsigned int ip;                  
    unsigned short int port;                
    char name[NAME_LENGTH];   

} ChatNode;



// ChatNodeListElement is one element of a chat node list
typedef struct chat_node_list_element_struct
{
    ChatNode chat_node;
    struct chat_node_list_element_struct* next;

} ChatNodeListElement;


// ChatNodes is the list of any number of chat nodes
typedef struct chat_node_list_struct
{
    ChatNodeListElement* first;
    ChatNodeListElement* last;

} ChatNodes;


// *********************************************
// * Function prototype declarations
// *********************************************

// create a single chat node from its IP, port and name
ChatNode* chat_node_new (unsigned int ip, unsigned short int port, char* name);

// create a new, empty list of chat nodes 
ChatNodes* chat_nodes_new (void);

// add a copy of a chat node to the end of a list
void chat_nodes_add_node (ChatNodes* chat_nodes, ChatNode* chat_node);

// remove the chat node that equals the given one from a list
bool chat_nodes_remove_node (ChatNodes* chat_nodes, ChatNode* chat_node);

// check two chat nodes for equality (same IP and same port) 
bool chat_node_equal (ChatNode* chat_node_1, ChatNode* chat_node_2);

#endif
