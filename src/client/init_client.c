#include "command.h"
#include "client.h"
#include "event_queue.h"
#include <stdlib.h>
#include <string.h>

void init_client(client_t *client, int socketId)
{
    client->socketId = socketId;
    client->next = 0;
    client->prev = 0;
    client->buffer = 0;
    client->egg = 0;
    client->commandQueue = 0;
    client->team = 0;
    client->eventQueue = 0;
    client->level = 1;
    client->id = -1;
    client->permanentEventQueue = 0;
    memset(client->inventory, 0, sizeof(int) * ITEM_COUNT);
    init_send_buffer(&client->sendBuffer);
    client->inventory[FOOD] = 10;
}

client_t *create_client(int socketId)
{
    client_t *client = malloc(sizeof(client_t));

    init_client(client, socketId);
    return client;
}
