#include <stdlib.h>
#include <time.h>
#include "event_queue.h"
#include "server.h"

void init_server(server_t *server)
{
    srand(time(NULL));
    server->frequence = 0;
    server->port = 0;
    server->socketId = 0;
    server->isOpen = 0;
    server->teams = 0;
    server->gui = 0;
    server->totalConnections = 0;
    init_map(&server->map);
    server->eventManager = 0;
    server->serverEvents =
        create_event_queue(&server->eventManager, ALL);
    server->winningTeam = 0;
    spawn_items(0, 0, server, 0);
}
