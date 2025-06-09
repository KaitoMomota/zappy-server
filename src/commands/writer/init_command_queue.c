#include <stdlib.h>
#include "client.h"

command_queue_t *init_queue_command(int packetId, void *data)
{
    command_queue_t *queue = malloc(sizeof(command_queue_t));

    queue->data = data;
    queue->packetId = packetId;
    queue->next = 0;
    queue->prev = 0;
    return queue;
}
