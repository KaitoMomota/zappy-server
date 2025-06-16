#include "commands/eject.h"
#include <stdio.h>
#include <string.h>

int eject_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", EJECT_NAME);
}

int eject_unserialise(char **str, void **)
{
    return !strcmp(str[0], EJECT_NAME);
}

static int has_same_position(egg_t *firstEgg, egg_t *secondEgg)
{
    return firstEgg && secondEgg && 
        firstEgg->xPosition == secondEgg->xPosition &&
        firstEgg->yPosition == secondEgg->yPosition;
}

static void push(client_t *pusher, client_t *victim, poll_manager_t *pm,
    server_t *server)
{
    return;
}

int eject_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    tile_t *tile = get_player_tile(&server->map, cl->client);

    if (!tile || !cl->client->egg)
        return 0;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client->egg && has_same_position(client->egg, cl->client->egg)) {
            push(cl->client, client, pm, server);
        }
    }
    client_send(pm, cl->client, OK_ID, 0);
    return 1;
}
