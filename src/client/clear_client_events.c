#include "event_queue.h"
#include "client.h"

void clear_client_events(client_t *client)
{
    if (!client || !client->eventQueue)
        return;
    for (event_t *event = client->eventQueue->event; event;
        event = event->next)
        remove_event_from_queue(client->eventQueue, event);
    for (event_t *event = client->permanentEventQueue->event; event;
        event = event->next)
        remove_event_from_queue(client->permanentEventQueue, event);
}
