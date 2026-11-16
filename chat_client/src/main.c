//
//  main.c - chat CLIENT
//
//  FULLY FUNCTIONAL: reads the properties and kicks off the client by
//  starting the sender and the receiver thread.
//
//  Flow (see architecture diagram):
//    1. main(): read properties
//    2. main(): start sender and receiver threads, passing the
//       properties to both; then wait for the receiver thread with
//       pthread_join()
//
//  Startup order: main() does NOT wait for the receiver's listen() to
//  complete. Receiver setup and keyboard input may overlap.
//
//  The client terminates through exit() - either in the sender thread
//  (local SHUTDOWN) or in the receiver (SHUTDOWN delivered by the server).
//
//  Usage: chat_client [properties_file]
//         (defaults to "client.properties" in the current directory)
//

#define DBG
#include "dbg.h"

#include "main.h"


int main(int argc, char** argv)
{
    char*       properties_file = DEFAULT_PROPERTIES_FILE;
    Properties* properties;

    pthread_t   sender_thread;
    pthread_t   receiver_thread;


    // ------------------------------------------------------------------
    // 1. READ PROPERTIES
    // ------------------------------------------------------------------

    // a properties file may be given on the command line, so several
    // clients (with different names / ports) can run on one machine
    if (argc > 1)
    {
        properties_file = argv[1];
    }

    // property_read_properties() exits the program if the file is missing
    properties = property_read_properties(properties_file);


    // ------------------------------------------------------------------
    // 2. START SENDER AND RECEIVER THREADS
    // ------------------------------------------------------------------

    // sender thread: keyboard input -> events to the server
    probe(pthread_create(&sender_thread, NULL, send_to_server, properties) == 0,
          "Creating the sender thread failed");

    // receiver thread: own listening socket <- events from the server
    probe(pthread_create(&receiver_thread, NULL, receive_from_server, properties) == 0,
          "Creating the receiver thread failed");

    // wait for the receiver thread; normally the client ends earlier
    // through exit() (SHUTDOWN), which terminates all threads
    pthread_join(receiver_thread, NULL);

    return EXIT_SUCCESS;

error:
    exit(EXIT_FAILURE);
}
