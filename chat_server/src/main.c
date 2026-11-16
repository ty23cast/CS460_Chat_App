
#define DBG
#include "dbg.h"

#include "main.h"


// *********************************************
// * Shared data
// *********************************************

// list of all registered chat participants
ChatNodes* chat_nodes;

// protects chat_nodes with mutex
pthread_mutex_t mutex_chat_node_list = PTHREAD_MUTEX_INITIALIZER;


int main(int argc, char** argv)
{
    // variables pertaining to server setup with properties file
    char* properties_file = DEFAULT_PROPERTIES_FILE;
    Properties* properties;
    char* server_port_string;
    int server_port;

    // variables pertaining to setting up socket
    int server_socket;
    int client_socket;
    int* client_socket_ptr;
    struct sockaddr_in server_address;
    int yes = 1;

    pthread_t thread;

    // Initialize server

    // a properties file may be given on the command line
    if (argc > 1)
    {
        properties_file = argv[1];
    }

    // create the empty list of registered participants
    chat_nodes = chat_nodes_new();

    // read the properties and get the port to listen on
    properties = property_read_properties(properties_file);
    server_port_string = property_get_property(properties, PROPERTY_SERVER_PORT);
    probe(server_port_string, "Property \"%s\" not found in \"%s\"",
          PROPERTY_SERVER_PORT, properties_file);

    server_port = atoi(server_port_string);
    probe(server_port > 0 && server_port <= 65535,
          "Invalid server port \"%s\"", server_port_string);

    // ignore SIGPIPE
    signal(SIGPIPE, SIG_IGN);


    // Prepare socket

    // create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    probe(server_socket != -1, "Creating the server socket failed");

    // allow the port to be reused right after the server was restarted
    probe(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == 0,
          "setsockopt() failed");

    // bind to the server port
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family      = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port        = htons(server_port);

    probe(bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) == 0,
          "Binding to port %d failed", server_port);

    // start listening for client connections
    probe(listen(server_socket, NUM_CONNECTIONS) == 0, "listen() failed");

    log_info("Chat server listening on port %d", server_port);


    // Main loop
    while (true)
    {
        // wait for a client connection
        client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1)
        {
            log_warn("accept() failed, continuing");
            continue;
        }

        // hand the accepted socket to the handler
        client_socket_ptr = (int*) malloc(sizeof(int));
        if (client_socket_ptr == NULL)
        {
            log_err("malloc() failed, dropping connection");
            close(client_socket);
            continue;
        }
        *client_socket_ptr = client_socket;

        // create a request handler for this connection
        if (pthread_create(&thread, NULL, talk_to_client, client_socket_ptr) != 0)
        {
            log_err("pthread_create() failed, dropping connection");
            close(client_socket);
            free(client_socket_ptr);
            continue;
        }

        // detach thread
        pthread_detach(thread);

    }

    // the server terminates through SHUTDOWN_ALL so this should never be reached
    return EXIT_SUCCESS;

error:
    exit(EXIT_FAILURE);
}
