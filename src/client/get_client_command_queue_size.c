#include "event_queue.h"
#include "client.h"

int get_client_command_queue_size(client_t *client)
{
    event_queue_t *commandQueue = client->eventQueue;
    int count = 0;

    if (!commandQueue)
        return 0;
    for (event_t *event = commandQueue->event; event; event = event->next)
        count++;
    return count;
}
