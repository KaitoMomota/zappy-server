
#include "client.h"

int remove_client(client_t **clients, client_t *client)
{
    if (client == *clients)
        *clients = client->next;
    if (client->prev)
        client->prev->next = client->next;
    if (client->next)
        client->next->prev = client->prev;
    client->prev = 0;
    client->next = 0;
    return 1;
}

int remove_client_by_fd(client_t **clients, int fd)
{
    client_t *cpy = *clients;

    for (; cpy; cpy = cpy->next) {
        if (cpy->socketId == fd)
            return remove_client(clients, cpy);
    }
    return 0;
}
