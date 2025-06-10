#include <stdlib.h>
#include "event_queue.h"

event_queue_t *create_event_queue(enum EventQueueType type)
{
    event_queue_t *queue = malloc(sizeof(event_queue_t));

    queue->queueType = type;
    queue->event = 0;
    return queue;
}
