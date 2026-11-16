
#define DBG
#include "dbg.h"

#include "main.h"
#include "text_color.h"


void* receive_from_server(void* arg)
{
    // variables pertaining to properties 
    Properties* properties = (Properties*) arg;
    char* my_port_string;
    int my_port;

    // properties pertaining to socket
    int listening_socket;
    int server_socket;
    int* server_socket_ptr;
    struct sockaddr_in my_address;
    int yes = 1;

    pthread_t thread;


    // Create socket

    // the port this client receives events on
    my_port_string = property_get_property(properties, PROPERTY_MY_PORT);
    probe(my_port_string, "Property \"%s\" not found", PROPERTY_MY_PORT);
    my_port = atoi(my_port_string);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    probe(listening_socket != -1, "Creating the listening socket failed");

    probe(setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == 0,
          "setsockopt() failed");

    // Set up information 
    memset(&my_address, 0, sizeof(my_address));
    my_address.sin_family      = AF_INET;
    my_address.sin_addr.s_addr = htonl(INADDR_ANY);
    my_address.sin_port        = htons(my_port);

    probe(bind(listening_socket, (struct sockaddr*) &my_address, sizeof(my_address)) == 0,
          "Binding to port %d failed", my_port);

    probe(listen(listening_socket, NUM_CONNECTIONS) == 0, "listen() failed");

    debug("Receiver listening on port %d", my_port);


    // Main loop
    while (true)
    {
        // wait for a server connection
        server_socket = accept(listening_socket, NULL, NULL);
        if (server_socket == -1)
        {
            log_warn("accept() failed, continuing");
            continue;
        }

        // create a detached handler thread and pass it the socket
        server_socket_ptr = (int*) malloc(sizeof(int));
        if (server_socket_ptr == NULL)
        {
            close(server_socket);
            continue;
        }
        *server_socket_ptr = server_socket;

        if (pthread_create(&thread, NULL, connection_to_server, server_socket_ptr) != 0)
        {
            log_err("pthread_create() failed, dropping connection");
            close(server_socket);
            free(server_socket_ptr);
            continue;
        }
        pthread_detach(thread);

    }

    return NULL;

error:
    exit(EXIT_FAILURE);
}


void* connection_to_server(void* arg)
{
    // get the accepted socket and release the memory the loop allocated
    int server_socket = *((int*) arg);
    free(arg);

    Message message;


    // Receive Message
    if (!message_receive(server_socket, &message))
    {
        log_warn("Receiving a message from the server failed");
        close(server_socket);
        pthread_exit(NULL);
    }


    // Dispatch it
    switch (message.type)
    {
        case NOTE:
        
            // TODO... 
            break;

        case JOINING:

            // TODO...
            break;

        case LEFT:
            // TODO 
            break;

        case SHUTDOWN:

            // TODO... 
            close(server_socket);

            // exit() terminates the ENTIRE client
            exit(EXIT_SUCCESS);

        default:

            log_warn("Unknown message type %d received, ignored", message.type);
            break;
    }


    // Close Connection
    close(server_socket);
    pthread_exit(NULL);
}
