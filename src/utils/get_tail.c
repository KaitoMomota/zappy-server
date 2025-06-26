#include "client.h"

command_queue_t *get_tail(command_queue_t *queue)
{
    while (queue && queue->next)
        queue = queue->next;
    return queue;
}
