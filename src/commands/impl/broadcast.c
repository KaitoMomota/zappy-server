#include "utilitary.h"
#include "commands/broadcast.h"
#include "commands/pbc.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

char *broadcast_serialise(void *data)
{
    broadcast_t *broadcast = (broadcast_t *) data;
    int size = snprintf(NULL, 0, "message %d, %s\n", broadcast->direction,
        broadcast->message);
    char *rsp = calloc(size + 1, sizeof(char));

    snprintf(rsp, size + 1, "message %d, %s\n", broadcast->direction,
        broadcast->message);
    return rsp;
}

int broadcast_unserialise(char **args, void **arg)
{
    if (get_argc(args) != 2)
        return 0;
    *arg = strdup(args[1]);
    return 1;
}

static int get_direction_by_normalised_vector(int nx, int ny)
{
    if (nx == 0 && ny == -1)
        return 0;
    if (nx == -1 && ny == -1)
        return 1;
    if (nx == -1 && ny == 0)
        return 2;
    if (nx == -1 && ny == 1)
        return 3;
    if (nx == 0 && ny == 1)
        return 4;
    if (nx == 1 && ny == 1)
        return 5;
    if (nx == 1 && ny == 0)
        return 6;
    if (nx == 1 && ny == -1)
        return 7;
    return -1;
}

static int wrap_coord(int diff, int max)
{
    if (diff > max / 2)
        return diff - max;
    if (diff < - max / 2)
        return diff + max;
    return diff;
}

static int get_broadcast_direction(client_t *e, client_t *t, map_t *map)
{
    int dx = wrap_coord(e->egg->xPosition - t->egg->xPosition, map->width);
    int dy = wrap_coord(e->egg->yPosition - t->egg->yPosition, map->height);
    int nx = 0;
    int ny = 0;

    if (dx > 0)
        nx = 1;
    if (dx < 0)
        nx = -1;
    if (dy > 0)
        ny = 1;
    if (dy < 0)
        ny = -1;
    return get_direction_by_normalised_vector(nx, ny);
}

static int are_in_same_position(client_t *c1, client_t *c2)
{
    return c1->egg && c2->egg && c1->egg->xPosition == c2->egg->xPosition &&
        c1->egg->yPosition == c2->egg->yPosition;
}

static broadcast_t *init_broadcast(client_t *emitter, client_t *target,
    map_t *map)
{
    int direction = 0;
    broadcast_t *broadcast = 0;

    if (direction == -1)
        return 0;
    if (!are_in_same_position(emitter, target))
        direction = broadcastHelper[target->egg->direction].
            tilesId[get_broadcast_direction(emitter, target, map)];
    broadcast = malloc(sizeof(broadcast_t));
    broadcast->direction = direction;
    return broadcast;
}

static void inform_gui(server_t *server, poll_manager_t *pm,
    client_target_t *cl, char *message)
{
    pbc_t *pbc = malloc(sizeof(pbc_t));

    pbc->emitter = cl->client;
    pbc->message = message;
    gui_send(pm, server, PBC_ID, pbc);
}

int broadcast_execute(void *data, poll_manager_t *pm, server_t *serv,
    client_target_t *cl)
{
    broadcast_t *bc = 0;

    if (!cl->client->egg)
        return 0;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client == cl->client || !client->egg)
            continue;
        bc = init_broadcast(cl->client, client, &serv->map);
        bc->message = (char *) data;
        client_send(pm, client, BROADCAST_ID, bc);
    }
    client_send(pm, cl->client, OK_ID, 0);
    inform_gui(serv, pm, cl, data);
    return 1;
}
