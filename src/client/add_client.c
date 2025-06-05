#include "client.h"

int add_client(client_t **clients, client_t *client)
{
    if (!client)
        return 0;
    if (!clients || !*clients) {
        *clients = client;
        return 1;
    }
    client->next = *clients;
    (*clients)->prev = client;
    *clients = client;
    return 1;
}
