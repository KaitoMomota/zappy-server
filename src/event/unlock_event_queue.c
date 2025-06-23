#include "event_queue.h"

void unlock_event_queue(event_queue_t *queue)
{
    queue->isBlocked = 0;
}
