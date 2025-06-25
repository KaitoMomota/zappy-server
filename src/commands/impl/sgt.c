#include <string.h>
#include <stdio.h>
#include "commands/sgt.h"

int sgt_serialise(void *data, int toWriteIn)
{
    server_t *server = (server_t *) data;

    return dprintf(toWriteIn, "%s %d\n", SGT_NAME, server->frequence);
}

int sgt_unserialise(char **command, void **)
{
    return !strcmp(command[0], SGT_NAME);
}

int sgt_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    client_send(pm, target->client, SGT_ID, server);
    return 1;
}
