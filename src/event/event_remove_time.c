#include "event_queue.h"

// TODO: TO REFACTOR
static void remove_time_from_queue(event_queue_t *queue, int time)
{
    event_t *lastEvent = 0;

    if (!queue || !queue->event)
        return;
    lastEvent = queue->event;
    if (queue->queueType == ONE_BY_ONE) {
        while (lastEvent->next)
            lastEvent = lastEvent->next;
        lastEvent->executeIn -= time;
        return;
    }
    for (event_t *event = queue->event; event; event = event->next)
        event->executeIn -= time;
}

void event_remove_time(event_queue_manager_t *eventManager, int time)
{
    event_queue_t *currentQueue = 0;

    if (!eventManager || !eventManager->eventQueue)
        return;
    while (eventManager && eventManager->eventQueue) {
        currentQueue = eventManager->eventQueue;
        if (!currentQueue)
            break;
        if (!currentQueue->isBlocked)
            remove_time_from_queue(eventManager->eventQueue, time);
        eventManager = eventManager->next;
    }
}
