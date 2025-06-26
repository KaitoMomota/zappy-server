#include <stdio.h>
#include <string.h>
#include "commands/connect_nbr.h"

int connect_nbr_serialise(void *data, int toWriteIn)
{
    team_t *team = (team_t *) data;

    return dprintf(toWriteIn, "%d\n", team->remainingConnections);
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
