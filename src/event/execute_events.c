#include "event_queue.h"

static void execute_queue_one_by_one(event_queue_t *eventQueue,
    server_t *server, client_t **clients, poll_manager_t *pm)
{
    event_t *tryExecute = eventQueue->event;

    if (!tryExecute)
        return;
    while (tryExecute->next)
        tryExecute = tryExecute->next;
    if (tryExecute->executeIn <= 100)
        tryExecute->eventMethod(&tryExecute->data, pm, server, clients);
    if (tryExecute->executeIn <= 100 && tryExecute->data.eventType != ETERNAL)
        remove_event_from_queue(eventQueue, tryExecute);
    if (tryExecute->executeIn <= 100 && tryExecute->data.eventType == ETERNAL)
        tryExecute->executeIn = tryExecute->executeInCpy;
}

static void execute_queue(event_queue_t *eventQueue,
    server_t *server, client_t **clients, poll_manager_t *pm)
{
    if (eventQueue->queueType == ONE_BY_ONE) {
        execute_queue_one_by_one(eventQueue, server, clients, pm);
        return;
    }
    for (event_t *event = eventQueue->event; event; event = event->next) {
        if (event->executeIn <= 0)
            event->eventMethod(&event->data, pm, server, clients);
        if (eventQueue->isBlocked)
            return;
        if (event->executeIn <= 0 && event->data.eventType != ETERNAL)
            remove_event_from_queue(eventQueue, event);
        if (event->executeIn <= 0 && event->data.eventType == ETERNAL)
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
        if (!currentQueue->isBlocked)
            execute_queue(eventManager->eventQueue, server, clients, pm);
        eventManager = eventManager->next;
    }
}
