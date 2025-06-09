#include "client.h"
#include <stdio.h>

int remove_command_from_queue(client_t *client, command_queue_t *command)
{
    if (!client || !command)
        return 0;
    if (client->commandQueue == command)
        client->commandQueue = command->next;
    if (command->prev)
        command->prev->next = command->next;
    if (command->next)
        command->next->prev = command->prev;
    command->prev = 0;
    command->next = 0;
    return 1;
}
