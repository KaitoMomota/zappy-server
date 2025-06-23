#include "client.h"

int is_still_connected(client_t **clients, int socketId)
{
    for (client_t *client = *clients; client; client = client->next) {
        if (client->socketId == socketId)
            return 1;
    }
    return 0;
}
