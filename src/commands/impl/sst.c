#include "commands/sst.h"
#include "event_queue.h"
#include "utilitary.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *sst_serialise(void *data)
{
    server_t *server = (server_t *) data;
    int size = snprintf(NULL, 0, "%s %d\n", SST_NAME, server->frequence);
    char *result = calloc(size + 1, sizeof(char));

    snprintf(result, size + 1, "%s %d\n", SST_NAME, server->frequence);
    return result;
}

int sst_unserialise(char **command, void **data)
{
    sst_t *sst = 0;
    int frequency = 0;

    if (get_argc(command) != 2 || strcmp(command[0], SST_NAME)
        || !is_str_num(command[1]))
        return 0;
    frequency = atoi(command[1]);
    if (frequency <= 0)
        return 0;
    sst = malloc(sizeof(sst_t));
    sst->frequence = atoi(command[1]);
    *data = sst;
    return 1;
}

static void change_queue_frequency(event_queue_t *eventQueue, server_t *server,
    int newFrequence)
{
    for (event_t *event = eventQueue->event; event; event = event->next) {
        event->executeInCpy *= ((double) server->frequence / (double)
            newFrequence);
        event->executeIn *= ((double) server->frequence / (double)
            newFrequence);
    }
}

static void change_queues_frequency(server_t *server,
    int newFrequence)
{
    event_queue_manager_t *eventManager = server->eventManager;
    event_queue_t *currentQueue = 0;

    if (!eventManager || !eventManager->eventQueue)
        return;
    while (eventManager && eventManager->eventQueue) {
        currentQueue = eventManager->eventQueue;
        if (!currentQueue)
            break;
        change_queue_frequency(currentQueue, server, newFrequence);
        eventManager = eventManager->next;
    }
}

int sst_execute(void *data, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    sst_t *sst = (sst_t *) data;

    change_queues_frequency(server, sst->frequence);
    server->frequence = sst->frequence;
    client_send(pm, target->client, SST_ID, server);
    return 1;
}
