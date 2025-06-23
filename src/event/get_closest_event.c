#include "event_queue.h"

static void get_closest_event_in_queue(event_queue_t *eventQueue,
    event_t **toCompare)
{
    event_t *event = eventQueue->event;

    if (!event)
        return;
    if (eventQueue->queueType == ONE_BY_ONE) {
        while (event->next)
            event = event->next;
        if (event && (!toCompare || !*toCompare ||
            event->executeIn < (*toCompare)->executeIn))
            *toCompare = event;
        return;
    }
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
        if (!currentQueue->isBlocked)
            get_closest_event_in_queue(eventManager->eventQueue, &foundEvent);
        eventManager = eventManager->next;
    }
    return foundEvent;
}
