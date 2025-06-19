#include "poll_manager.h"
#include "command.h"
#include "commands/look.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *look_tiles_to_string(look_tile_t *obj, map_t *map,
    client_t *clients)
{
    int size = 0;
    tile_t **tiles = 0;
    char *toReturn = 0;

    while (obj[size].xPosition != -1)
        size++;
    tiles = calloc(size, sizeof(tile_t *));
    for (int i = 0; i < size; i++)
        tiles[i] = get_tile_at(map, obj[i].xPosition, obj[i].yPosition);
    toReturn = tiles_to_string(tiles, size, clients, obj);
    free(tiles);
    return toReturn;
}

int look_serialise(void *data, int toWriteIn)
{
    look_response_t *lookResponse = data;
    tile_t *tile = 0;
    look_tile_t *obj = lookResponse->tiles;
    char *toWriteOut = look_tiles_to_string(obj, lookResponse->map,
        lookResponse->clients);

    return dprintf(toWriteIn, "%s\n", toWriteOut);
}

int look_unserialise(char **command, void **)
{
    return !strcmp(command[0], LOOK_NAME);
}

static int my_cool_modulo(int x, int y)
{
    int toReturn = x % y;

    return toReturn < 0 ? toReturn + y : toReturn;
}

static void init_look_tile(map_t *map, look_tile_t *tile, int x, int y)
{
    tile->xPosition = my_cool_modulo(x, map->width);
    tile->yPosition = my_cool_modulo(y, map->height);
}

static void fill_look_tiles(look_tile_t *c, server_t *serv, client_t *cl,
    int positions[DIRECTION_COUNT][4])
{
    int lookIndex = 0;
    int fX = positions[cl->egg->direction][2];
    int fY = positions[cl->egg->direction][3];
    int sX = positions[cl->egg->direction][0];
    int sY = positions[cl->egg->direction][1];

    for (int i = 0; i <= cl->level; i++) {
        for (int j = 0; j < 2 * i + 1; j++) {
            init_look_tile(&serv->map, &c[lookIndex],
                cl->egg->xPosition + i * fX - i * sX + j * sX,
                cl->egg->yPosition + i * fY - i * sY + j * sY);
            lookIndex++;
        }
    }
    c[lookIndex].xPosition = -1;
    c[lookIndex].yPosition = -1;
}

static void send_look(poll_manager_t *pm, server_t *serv,
    client_target_t *cl, look_tile_t *lookTiles)
{
    look_response_t *lookResponse = malloc(sizeof(look_response_t));

    lookResponse->map = &serv->map;
    lookResponse->tiles = lookTiles;
    lookResponse->clients = *cl->clients;
    client_send(pm, cl->client, LOOK_ID, lookResponse);
}

int look_execute(void *, poll_manager_t *pm, server_t *serv,
    client_target_t *cl)
{
    look_tile_t *cases = 0;
    int totalGridcases = 0;
    int lookIndex = 0;
    int positions[DIRECTION_COUNT][4] = {
        {1, 0, 0, -1},
        {0, -1, 1, 0},
        {-1, 0, 0, 1},
        {0, 1, -1, 0}
    };

    if (!cl->client || !cl->client->egg)
        return 0;
    totalGridcases = (cl->client->level + 1) * (cl->client->level + 1);
    cases = calloc(totalGridcases + 1, sizeof(look_tile_t));
    fill_look_tiles(cases, serv, cl->client, positions);
    send_look(pm, serv, cl, cases);
    return 1;
}
