#include "poll_manager.h"
#include "server.h"

int poll_add_server(poll_manager_t *poll, server_t *server)
{
    if (!server || !server->socketId == 0)
        return 0;
    return poll_insert(poll, server->socketId, POLLIN);
}
