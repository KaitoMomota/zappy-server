#include <stdio.h>
#include <stddef.h>
#include <unistd.h>
#include "poll_manager.h"

int poll_client(poll_manager_t *pollManager, server_t *server,
    client_t **clients, client_event_t *clientEvent)
{
    char readBuffer[BUFFER_SIZE] = {0};
    size_t readedChars = 0;

    if (clientEvent->event & POLLIN) {
        readedChars = read(clientEvent->client->socketId, readBuffer,
            BUFFER_SIZE);
        if (readedChars == 0)
            return 0;
        printf("[*] Received: %s\n", readBuffer);
    }
    return 1;
}
