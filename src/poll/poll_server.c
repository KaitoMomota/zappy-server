#include <sys/socket.h>
#include "poll_manager.h"

int poll_server(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    int otherSocket = accept(server->socketId, 0, 0);

    if (otherSocket < 0)
        return 0;
    return server_add_client(pollManager, clients, otherSocket, POLLIN);
}
