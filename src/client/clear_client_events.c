#include "event_queue.h"
#include "client.h"

void clear_client_events(client_t *client)
{
    event_t *event = 0;
    event_t *toRemove = 0;

    if (!client || !client->eventQueue)
        return;
    event = client->eventQueue->event;
    while (event) {
        toRemove = event;
        event = event->next;
        remove_event_from_queue(client->eventQueue, toRemove);
    }
    event = client->permanentEventQueue->event;
    while (event) {
        toRemove = event;
        event = event->next;
        remove_event_from_queue(client->permanentEventQueue, toRemove);
    }
}
