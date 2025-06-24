#include "poll_manager.h"
#include <stdlib.h>

int server_remove_client(server_t *server, poll_manager_t *poll,
    client_t **clients, int socketId)
{
    client_t *toRemove = get_client_by_fd(*clients, socketId);

    if (!toRemove || !remove_client(clients, toRemove))
        return 0;
    if (!poll_remove_client(poll, toRemove))
        return 0;
    if (toRemove->team)
        toRemove->team->remainingConnections++;
    if (toRemove->egg) {
        toRemove->egg->socketId = -1;
        toRemove->egg->xPosition = rand() % server->map.width;
        toRemove->egg->yPosition = rand() % server->map.height;
        toRemove->egg->direction = rand() % DIRECTION_COUNT;
    }
    if (toRemove == server->gui)
        server->gui = 0;
    clear_client_events(toRemove);
    free(toRemove);
    return 1;
}
