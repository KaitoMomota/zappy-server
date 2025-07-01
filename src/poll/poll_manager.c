#include "client.h"
#include "server.h"
#include "event_queue.h"
#include "utilitary.h"
#include "poll_manager.h"
#include <poll.h>
#include <stdio.h>
#include <time.h>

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
        server_remove_client(server, pollManager, clients, poll->fd);
}

static void execute_poll_server(poll_manager_t *pollManager, server_t *server,
    client_t **clients, event_queue_manager_t **queueManager)
{
    client_t *client = poll_server(pollManager, server, clients);

    if (client) {
        client->eventQueue = create_event_queue(queueManager, ONE_BY_ONE);
        client->permanentEventQueue = create_event_queue(queueManager, ALL);
    }
}

static int kill_dead_players(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    client_t *client = *clients;
    client_t *toRemove = 0;

    while (client) {
        toRemove = client;
        client = client->next;
        if (toRemove->isDead && !(*toRemove->sendBuffer.buffer))
            server_remove_client(server, pollManager, clients,
                toRemove->socketId);
    }
    return 1;
}

static int execute_poll(poll_manager_t *pollManager, server_t *server,
    client_t **clients, event_queue_manager_t **queueManager)
{
    for (int i = 0; i < pollManager->pollSize; i++) {
        if (pollManager->polls[i].revents == 0)
            continue;
        if (pollManager->polls[i].revents & POLLHUP) {
            server_remove_client(server, pollManager, clients, 
                pollManager->polls[i].fd);
            continue;
        }
        if (is_server(&pollManager->polls[i], server))
            execute_poll_server(pollManager, server, clients, queueManager);
        else
            execute_poll_client(pollManager, server, clients,
                &pollManager->polls[i]);
    }
    return kill_dead_players(pollManager, server, clients);
}

int execute_events(server_t *server, client_t **clients,
    server_manager_t *managers, struct timespec *start)
{
    struct timespec end;
    int elapsed;

    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = (end.tv_sec - start->tv_sec) * 1000 +
        (end.tv_nsec - start->tv_nsec) / 1000000;
    event_remove_time(managers->eventQueue, elapsed);
    events_execute(managers->eventQueue, server, clients,
        managers->pollManager);
    return 1;
}

int poll_loop(poll_manager_t *pollManager, server_t *server,
    client_t **clients, event_queue_manager_t **eventManager)
{
    int pollResult = -1;
    event_t *closestEvent = 0;
    struct timespec start;
    server_manager_t managers = {*eventManager, pollManager};

    if (!server->isOpen)
        return 0;
    if (pollManager->pollSize == 0)
        return 1;
    closestEvent = get_closest_event(*eventManager);
    printf("[*] Current Poll Size: %d\n", pollManager->pollSize);
    printf("[*] Closest Event happening in: %d\n", !closestEvent ?
        -1 : closestEvent->executeIn);
    clock_gettime(CLOCK_MONOTONIC, &start);
    pollResult = poll(pollManager->polls, pollManager->pollSize,
        closestEvent ? closestEvent->executeIn : -1);
    if (pollResult == -1)
        return 0;
    execute_events(server, clients, &managers, &start);
    return execute_poll(pollManager, server, clients, eventManager);
}
