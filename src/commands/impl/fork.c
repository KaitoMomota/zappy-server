#include "poll_manager.h"
#include "server.h"
#include "commands/fork.h"
#include "commands/enw.h"
#include <stdlib.h>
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

static void inform_gui(server_t *server, poll_manager_t *pm,
    client_target_t *cl, egg_t *createdEgg)
{
    enw_t *enw = malloc(sizeof(enw_t));

    enw->playerId = cl->client->id;
    enw->egg = createdEgg;
    gui_send(pm, server, ENW_ID, enw);
}

int fork_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    client_t *client = cl->client;
    team_t *team = client->team;
    egg_t *createdEgg = 0;

    if (!client || !team)
        return 0;
    createdEgg = create_egg(team, &server->map);
    team->remainingConnections++;
    client_send(pm, cl->client, OK_ID, 0);
    inform_gui(server, pm, cl, createdEgg);
    return 1;
}
