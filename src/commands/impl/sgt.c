#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "commands/sgt.h"

char *sgt_serialise(void *data)
{
    server_t *server = (server_t *) data;
    int size = snprintf(NULL, 0, "%s %d\n", SGT_NAME, server->frequence);
    char *result = calloc(size + 1, sizeof(char));

    snprintf(result, size + 1, "%s %d\n", SGT_NAME, server->frequence);
    return result;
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
