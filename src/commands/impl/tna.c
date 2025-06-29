#include "commands/tna.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char *tna_serialise(void *data)
{
    team_t *team = (team_t *) data;
    int size = snprintf(NULL, 0, "%s %s\n", TNA_NAME, team->teamName);
    char *result = calloc(size + 1, sizeof(char));

    snprintf(result, size + 1, "%s %s\n", TNA_NAME, team->teamName);
    return result;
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
