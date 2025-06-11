#include <stdlib.h>
#include "event_queue.h"

void remove_event_from_queue(event_queue_t *list, event_t *queue)
{
    if (list->event == queue)
        list->event = queue->next;
    if (queue->prev)
        queue->prev->next = queue->next;
    if (queue->next)
        queue->next->prev = queue->prev;
    queue->prev = 0;
    free(queue->data->data);
    free(queue->data);
}
