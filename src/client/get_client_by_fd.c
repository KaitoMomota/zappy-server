#include "client.h"

client_t *get_client_by_fd(client_t *clients, int socketId)
{
    for (; clients; clients = clients->next) {
        if (clients->socketId == socketId)
            return clients;
    }
    return 0;
}
