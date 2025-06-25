#include "commands/eject.h"
#include <stdio.h>
#include <stdlib.h>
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
    push_event_t *pushEvent = malloc(sizeof(push_event_t));

    pushEvent->victim = victim;
    pushEvent->dir = (pusher->egg->direction + 2) % DIRECTION_COUNT;
    if (pusher->egg->direction == UPWARDS)
        victim->egg->yPosition = victim->egg->yPosition == 0 ?
            server->map.height - 1 : victim->egg->yPosition - 1;
    if (pusher->egg->direction == BACKWARDS)
        victim->egg->yPosition = (victim->egg->yPosition + 1) %
            server->map.height;
    if (pusher->egg->direction == RIGHTWARDS)
        victim->egg->xPosition = (victim->egg->xPosition + 1) %
            server->map.width;
    if (pusher->egg->direction == LEFTWARDS)
        victim->egg->xPosition = victim->egg->xPosition == 0 ?
            server->map.width - 1 : victim->egg->xPosition - 1;
    client_send(pm, victim, PUSH_ID, pushEvent);
    gui_send(pm, server, PPO_ID, victim);
}

int eject_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    tile_t *tile = get_player_tile(&server->map, cl->client);

    if (!tile || !cl->client->egg)
        return 0;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client->egg && has_same_position(client->egg, cl->client->egg)
            && client != cl->client) {
            push(cl->client, client, pm, server);
        }
    }
    for (team_t **teams = server->teams; *teams; teams++) {
        delete_non_affiliated_eggs_at(server, *teams,
            (int[2]) {cl->client->egg->xPosition,
                cl->client->egg->yPosition}, pm);
    }
    client_send(pm, cl->client, OK_ID, 0);
    gui_send(pm, server, PEX_ID, cl->client);
    return 1;
}
