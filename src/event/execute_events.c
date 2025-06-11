#include "event_queue.h"

static void execute_queue(event_queue_t *eventQueue,
    server_t *server, client_t **clients, poll_manager_t *pm)
{
    for (event_t *event = eventQueue->event; event; event = event->next) {
        if (event->executeIn <= 100)
            event->eventMethod(event->data, pm, server, clients);
        if (event->executeIn <= 100 && event->data->eventType != ETERNAL)
            remove_event_from_queue(eventQueue, event);
        if (event->executeIn <= 100 && event->data->eventType == ETERNAL)
            event->executeIn = event->executeInCpy;
    }
}

void events_execute(event_queue_manager_t *eventManager,
    server_t *server, client_t **clients, poll_manager_t *pm)
{
    event_queue_t *currentQueue = 0;

    if (!eventManager || !eventManager->eventQueue)
        return;
    while (eventManager && eventManager->eventQueue) {
        currentQueue = eventManager->eventQueue;
        if (!currentQueue)
            break;
        execute_queue(eventManager->eventQueue, server, clients, pm);
        eventManager = eventManager->next;
    }
}
