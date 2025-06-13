#include "poll_manager.h"
#include <stdlib.h>

int server_remove_client(poll_manager_t *poll, client_t **clients,
    int socketId)
{
    client_t *toRemove = get_client_by_fd(*clients, socketId);

    if (!toRemove || !remove_client(clients, toRemove))
        return 0;
    if (!poll_remove_client(poll, toRemove))
        return 0;
    if (toRemove->team)
        toRemove->team->remainingConnections++;
    if (toRemove->egg)
        toRemove->egg->socketId = -1;
    clear_client_events(toRemove);
    free(toRemove);
    return 1;
}
