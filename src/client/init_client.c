#include "client.h"

void init_client(client_t *client, int socketId)
{
    client->socketId = socketId;
    client->next = 0;
    client->prev = 0;
}
