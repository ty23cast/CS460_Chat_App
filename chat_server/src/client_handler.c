
#define DBG
#include "dbg.h"

#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#include "main.h"
#include "client_handler.h"


void* talk_to_client(void* arg)
{
    // get the accepted socket and release the memory allocated
    int client_socket = *((int*) arg);
    free(arg);

    Message message;


    // Receive a message
    if (!message_receive(client_socket, &message))
    {
        log_warn("Receiving a message from a client failed");
        close(client_socket);
        pthread_exit(NULL);
    }


    // Close connection
    close(client_socket);

    // Dispatch by message type
    switch (message.type)
    {
        case JOIN:

            // a client wants to register as a chat participant.
            debug("JOIN from %s", message.chat_node.name);

            pthread_mutex_lock(&mutex_chat_node_list);

            // TODO...

            pthread_mutex_unlock(&mutex_chat_node_list);
            break;

        case LEAVE:

            // a participant wants to leave the chat, 
            // the client keeps running and may join again later
            debug("LEAVE from %s", message.chat_node.name);

            pthread_mutex_lock(&mutex_chat_node_list);

            // TODO...

            pthread_mutex_unlock(&mutex_chat_node_list);
            break;

        case NOTE:

            // a participant sent a note to everybody else
            debug("NOTE from %s: %s", message.chat_node.name, message.note);

            pthread_mutex_lock(&mutex_chat_node_list);

            // TODO...

            pthread_mutex_unlock(&mutex_chat_node_list);
            break;

        case SHUTDOWN_ALL:

            // a participant wants to shut down the whole chat
            debug("SHUTDOWN_ALL from %s", message.chat_node.name);

            pthread_mutex_lock(&mutex_chat_node_list);

            // TODO...

            pthread_mutex_unlock(&mutex_chat_node_list);

            // terminate the entire server (including all threads)
            log_info("Chat server shutting down");
            exit(EXIT_SUCCESS);

        default:
            // anything else is not a valid client request
            log_warn("Unknown message type %d received, ignored", message.type);
            break;
    }


    // This threads exits but main continues
    pthread_exit(NULL);
}
