#include "poll_manager.h"
#include "server.h"
#include "client.h"

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags)
{
    client_t *client = create_client(socketId);

    if (!add_client(clients, client))
        return 0;
    return poll_add_client(poll, client, flags);
}

