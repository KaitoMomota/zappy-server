#include "poll_manager.h"
#include "server.h"
#include "commands/fork.h"
#include <stdio.h>
#include <string.h>

int fork_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", FORK_NAME);
}

int fork_unserialise(char **commandLine, void **)
{
    return !strcmp(commandLine[0], FORK_NAME);
}

int fork_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    client_t *client = cl->client;
    team_t *team = client->team;

    if (!client || !team)
        return 0;
    create_egg(team, &server->map);
    team->remainingConnections++;
    client_send(pm, cl->client, OK_ID, 0);
    return 1;
}
