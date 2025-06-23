#include <stdlib.h>
#include "event_queue.h"

event_queue_t *create_event_queue(event_queue_manager_t **manager,
    enum EventQueueType type)
{
    event_queue_t *queue = malloc(sizeof(event_queue_t));
    event_queue_manager_t *newManager = malloc(sizeof(event_queue_manager_t));

    queue->queueType = type;
    queue->event = 0;
    queue->isBlocked = 0;
    newManager->eventQueue = queue;
    newManager->prev = 0;
    newManager->next = 0;
    if (!manager || !*manager) {
        *manager = newManager;
        return queue;
    }
    newManager->next = *manager;
    (*manager)->prev = newManager;
    *manager = newManager;
    return queue;
}
