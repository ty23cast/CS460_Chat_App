

#define DBG
#include "dbg.h"

#include "main.h"


// helper to figure out which command a line of user input is
static int get_command(char* input);


void* send_to_server(void* arg)
{
    Properties* properties = (Properties*) arg;

    unsigned int server_ip;
    unsigned short int server_port;
    ChatNode* me;              
    bool has_joined = false; 

    char input[INPUT_LENGTH];
    Message* message;


    // Read configuration
    server_ip = 0;
    server_port = 0;
    me = NULL;
    (void) properties;


    // Main loop
    while (true)
    {
        // Wait for input
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            // end of input so treat it like SHUTDOWN
            strcpy(input, "SHUTDOWN");
        }

        // remove the trailing newline
        input[strcspn(input, "\n")] = '\0';

        // ignore empty lines
        if (input[0] == '\0')
        {
            continue;
        }


        // Send event + update state
        switch (get_command(input))
        {
            case JOIN:

                // a client that has joined before can't join again
                if (has_joined)
                {
                    printf("You already joined the chat.\n");
                    break;
                }

                // TODO... 


                message = message_new(JOIN, me, NULL);
                if (message_send_to_address(server_ip, server_port, message))
                {
                    has_joined = true;
                }
                else
                {
                    printf("Joining the chat failed.\n");
                }
                free(message);
                break;

            case LEAVE:
            
                // leaving requires having joined before
                if (!has_joined)
                {
                    printf("You have not joined the chat.\n");
                    break;
                }

                // TODO.. 

                message = message_new(LEAVE, me, NULL);
                if (message_send_to_address(server_ip, server_port, message))
                {
                    has_joined = false;
                }
                else
                {
                    printf("Leaving the chat failed.\n");
                }
                free(message);
                break;

            case SHUTDOWN:
        
                // local shutdown, send LEAVE if joined, then terminate
                // the whole client
                if (has_joined)
                {
                    // TODO... 

                    message = message_new(LEAVE, me, NULL);
                    message_send_to_address(server_ip, server_port, message);
                    free(message);
                }

                // exit()
                exit(EXIT_SUCCESS);

            
            case SHUTDOWN_ALL:

                // only a chat participant may shut down the whole chat
                if (!has_joined)
                {
                    printf("You have not joined the chat.\n");
                    break;
                }

                // TODO... 

                message = message_new(SHUTDOWN_ALL, me, NULL);
                if (!message_send_to_address(server_ip, server_port, message))
                {
                    printf("Shutting down the chat failed.\n");
                }
                free(message);
                break;

            case NOTE:
                // any other text is a note,
                // sending a note requires having joined before
                if (!has_joined)
                {
                    printf("You have not joined the chat.\n");
                    break;
                }

                // TODO... 

                message = message_new(NOTE, me, input);
                if (!message_send_to_address(server_ip, server_port, message))
                {
                    printf("Sending the note failed.\n");
                }
                free(message);
                break;
        }

    }

    return NULL;
}


static int get_command(char* input)
{

    if (strncmp(input, "JOIN", 4) == 0 && (input[4] == '\0' || input[4] == ' '))
    {
        return JOIN;
    }

    if (strcmp(input, "LEAVE") == 0)
    {
        return LEAVE;
    }

    // check "SHUTDOWN ALL" before "SHUTDOWN"
    if (strcmp(input, "SHUTDOWN ALL") == 0)
    {
        return SHUTDOWN_ALL;
    }

    if (strcmp(input, "SHUTDOWN") == 0)
    {
        return SHUTDOWN;
    }

    // any other text is a note
    return NOTE;
}
