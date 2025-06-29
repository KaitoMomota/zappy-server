#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands/connect_nbr.h"

char *connect_nbr_serialise(void *data)
{
    team_t *team = (team_t *) data;
    int size = snprintf(NULL, 0, "%d\n", team->remainingConnections);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%d\n", team->remainingConnections);
    return response;
}

int connect_nbr_unserialise(char **commandLine, void **)
{
    return !strcmp(commandLine[0], CONNECT_NBR_NAME);
}

int connect_nbr_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    (void) server;
    client_send(pm, cl->client, CONNECT_NBR_ID, cl->client->team);
    return 1;
}
