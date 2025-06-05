#include "server.h"

void init_server(server_t *server)
{
    server->frequence = 0;
    server->port = 0;
    server->socketId = 0;
    server->isOpen = 0;
}
