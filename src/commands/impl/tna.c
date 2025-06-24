#include "commands/tna.h"
#include <string.h>
#include <stdio.h>

int tna_serialise(void *data, int toWriteIn)
{
    team_t *team = (team_t *) data;

    return dprintf(toWriteIn, "%s %s\n", TNA_NAME, team->teamName);
}

int tna_unserialise(char **command, void **)
{
    return !strcmp(command[0], TNA_NAME);
}

int tna_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    for (team_t **teams = server->teams; *teams; teams++)
        client_send(pm, target->client, TNA_ID, *teams);
    return 1;
}
