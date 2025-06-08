#include "client.h"
#include "server.h"
#include "poll_manager.h"
#include <poll.h>
#include <stdio.h>

static int is_server(struct pollfd *pollfd, server_t *server)
{
    return pollfd->fd == server->socketId;
}

static void execute_poll_client(poll_manager_t *pollManager, server_t *server,
    client_t **clients, struct pollfd *poll)
{
    client_event_t clientEvent = {
        .client = get_client_by_fd(*clients, poll->fd),
        .event = poll->revents
    };

    if (!poll_client(pollManager, server, clients, &clientEvent))
        server_remove_client(pollManager, clients, poll->fd);
}

static void execute_poll_server(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    poll_server(pollManager, server, clients);
}

static int execute_poll(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    for (int i = 0; i < pollManager->pollSize; i++) {
        if (pollManager->polls[i].revents == 0)
            continue;
        if (is_server(&pollManager->polls[i], server))
            execute_poll_server(pollManager, server, clients);
        else
            execute_poll_client(pollManager, server, clients,
                &pollManager->polls[i]);
    }
    return 1;
}

int poll_loop(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    int pollResult = -1;

    if (!server->isOpen)
        return 0;
    if (pollManager->pollSize == 0)
        return 1;
    printf("Current Poll Size: %d\n", pollManager->pollSize);
    pollResult = poll(pollManager->polls, pollManager->pollSize, -1);
    if (pollResult == -1)
        return 0;
    return execute_poll(pollManager, server, clients);
}
