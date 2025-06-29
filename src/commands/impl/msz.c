#include "commands/msz.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *msz_serialise(void *data)
{
    server_t *server = (server_t *) data;
    int size = snprintf(NULL, 0, "%s %d %d\n", MSZ_NAME, server->map.width,
        server->map.height);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s %d %d\n", MSZ_NAME, server->map.width,
        server->map.height);
    return response;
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
