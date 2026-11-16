
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "properties.h"
#include "chat_node.h"
#include "message.h"
#include "client_handler.h"


// *********************************************
// * Symbolic constants
// *********************************************

// properties file used if none given
#define DEFAULT_PROPERTIES_FILE "server.properties"

// server port in the properties file
#define PROPERTY_SERVER_PORT "SERVER_PORT"

// maximum pending connections
#define NUM_CONNECTIONS 10


// *********************************************
// * Shared data
// *********************************************

// list of all registered chat participants
extern ChatNodes* chat_nodes;

// protects chat_nodes
extern pthread_mutex_t mutex_chat_node_list;

#endif
