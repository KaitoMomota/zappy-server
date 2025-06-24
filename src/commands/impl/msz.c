#include "commands/msz.h"
#include <string.h>
#include <stdio.h>

int msz_serialise(void *data, int toWriteIn)
{
    server_t *server = (server_t *) data;

    return dprintf(toWriteIn, "%s %d %d\n", MSZ_NAME, server->map.width,
        server->map.height);
}

int msz_unserialise(char **command, void **)
{
    return !strcmp(command[0], MSZ_NAME);
}

int msz_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    client_send(pm, target->client, MSZ_ID, server);
    return 1;
}
