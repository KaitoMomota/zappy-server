#include "event_queue.h"

static void get_closest_event_in_queue(event_queue_t *eventQueue,
    event_t **toCompare)
{
    for (event_t *event = eventQueue->event; event; event = event->next) {
        if (!toCompare || !*toCompare
            || event->executeIn < (*toCompare)->executeIn)
            *toCompare = event;
    }
}

event_t *get_closest_event(event_queue_manager_t *eventManager)
{
    event_t *foundEvent = 0;
    event_queue_t *currentQueue = 0;

    if (!eventManager || !eventManager->eventQueue)
        return 0;
    while (eventManager && eventManager->eventQueue) {
        currentQueue = eventManager->eventQueue;
        if (!currentQueue)
            break;
        get_closest_event_in_queue(eventManager->eventQueue, &foundEvent);
        eventManager = eventManager->next;
    }
    return foundEvent;
}
