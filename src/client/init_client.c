#include "command.h"
#include "client.h"
#include <stdlib.h>
#include "event_queue.h"

void init_client(client_t *client, int socketId)
{
    client->socketId = socketId;
    client->next = 0;
    client->prev = 0;
    client->buffer = 0;
    client->isAuthentified = 0;
    client->commandQueue = 0;
    client->team = 0;
    client->eventQueue = create_event_queue(ONE_BY_ONE);
}

client_t *create_client(int socketId)
{
    client_t *client = malloc(sizeof(client_t));

    init_client(client, socketId);
    return client;
}
