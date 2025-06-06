#include "client.h"
#include "server.h"
#include "poll_manager.h"
#include <poll.h>

static int is_server(struct pollfd *pollfd, server_t *server)
{
    return pollfd->fd == server->socketId;
}

int poll_clients(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    int pollResult = -1;

    if (!server->isOpen)
        return 0;
    if (pollManager->pollSize == 0)
        return 1;
    pollResult = poll(pollManager->polls, pollManager->pollSize, -1);
    for (int i = 0; i < pollManager->pollSize; i++) {
        if (pollManager->polls[i].revents == 0)
            continue;
        if ((pollManager->polls[i].revents & POLLIN) &&
            is_server(&pollManager->polls[i], server))
                poll_server(pollManager, server, clients);
    }
    return 1;
}
