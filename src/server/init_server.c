#include "event_queue.h"
#include "server.h"

void init_server(server_t *server)
{
    server->frequence = 0;
    server->port = 0;
    server->socketId = 0;
    server->isOpen = 0;
    server->teams = 0;
    server->map.width = 0;
    server->map.height = 0;
    server->eventManager = 0;
    server->serverEvents =
        create_event_queue(&server->eventManager, ALL);
}
