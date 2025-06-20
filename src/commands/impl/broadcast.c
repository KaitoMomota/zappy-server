#include "utilitary.h"
#include "commands/broadcast.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

int broadcast_serialise(void *data, int toWriteIn)
{
    broadcast_t *broadcast = (broadcast_t *) data;

    return dprintf(toWriteIn, "message %d, %s\n", broadcast->direction,
        broadcast->message);
}

int broadcast_unserialise(char **args, void **arg)
{
    if (get_argc(args) != 2)
        return 0;
    *arg = strdup(args[1]);
    return 1;
}

static double scalar_product(int x1, int y1, int x2, int y2)
{
    double scalarProduct = 0.0;

    scalarProduct += x1 * x2;
    scalarProduct += y1 * y2;
    return scalarProduct;
}

static double calculate_norm(int x, int y)
{
    return sqrt(x * x + y * y);
}

static double calculate_vector_angle(int x1, int y1, int x2, int y2)
{
    double scalarProduct = 0.0;
    double norm1 = 0.0;
    double norm2 = 0.0;

    if (x1 == 0 && y1 == 0 || x2 == 0 && y2 == 0)
        return 180.0;
    scalarProduct = scalar_product(x1, y1, x2, y2);
    norm1 = calculate_norm(x1, y1);
    norm2 = calculate_norm(x2, y2);
    return acos(scalarProduct/(norm1 * norm2)) * (180 / M_PI);
}

static int get_broadcast_direction(client_t *emitter, client_t *target, map_t *map)
{
    int dx = target->egg->xPosition - emitter->egg->xPosition;
    int dy = target->egg->yPosition - emitter->egg->yPosition;
    double minAngle = -1;
    int direction = 0;
    double calculatedAngle = 0;
    int dirs[DIRECTION_COUNT * 2][2] = {{0, -1}, {-1, -1}, {-1, 0}, {-1, 1},
        {0, 1}, {1, 1}, {1, 0}, {1, -1}};

    if (dx > map->width / 2) dx -= map->width;
    if (dx < -map->width / 2) dx += map->width;
    if (dy > map->height / 2) dy -= map->height;
if (dy < -map->height / 2) dy += map->height;
    for (int i = 0; i < DIRECTION_COUNT * 2; i++) {
        calculatedAngle = calculate_vector_angle(dx, dy, dirs[i][0],
            dirs[i][1]);
        if (minAngle == -1 || calculatedAngle < minAngle) {
            minAngle = calculatedAngle;
            direction = i + 1;
        }
    }
    return direction;
}

static void transmit_broadcast(client_t *emitter, client_t *target,
    char *message, map_t *map, poll_manager_t *pm)
{
    int tileIndex = (get_broadcast_direction(emitter, target, map) +
        2 * target->egg->direction) % 8;
    broadcast_t *broadcast = malloc(sizeof(broadcast_t));

    broadcast->direction = tileIndex;
    broadcast->message = message;
    client_send(pm, target, BROADCAST_ID, broadcast);
}

int broadcast_execute(void *data, poll_manager_t *pm, server_t *serv, client_target_t *cl)
{
    if (!cl->client->egg)
        return 0;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client == cl->client || !client->egg)
            continue;
        transmit_broadcast(cl->client, client, data, &serv->map, pm);
    }
    client_send(pm, cl->client, OK_ID, 0);
    return 1;
}
