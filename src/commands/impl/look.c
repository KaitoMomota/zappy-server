#include "poll_manager.h"
#include "command.h"
#include "commands/look.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int look_serialise(void *data, int toWriteIn)
{
    look_response_t *lookResponse = data;
    tile_t *tile = 0;
    look_tile_t *obj = lookResponse->tiles;

    for (; (*obj).xPosition != -1; obj++) {
        printf("%s\n", "==============================");
        printf("Looking at %d %d\n", (*obj).xPosition, (*obj).yPosition);
        tile = get_tile_at(lookResponse->map, (*obj).xPosition,
            (*obj).yPosition);
        printf("[%s %d, %s %d, %s %d, %s %d, %s %d, %s %d, %s %d]\n",
        "food", tile->items[FOOD],
        "linemate", tile->items[LINEMATE],
        "deraumere", tile->items[DERAUMERE],
        "sibur", tile->items[SIBUR],
        "mendiane", tile->items[MENDIANE],
        "phiras", tile->items[PHIRAS],
        "thystame", tile->items[THYSTAME]);
        printf("%s\n", "==============================");
    }
    return dprintf(toWriteIn, "%s\n", "Look at console");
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
    if (x != -1 && y != -1) {
        tile->xPosition = my_cool_modulo(x, map->width);
        tile->yPosition = my_cool_modulo(y, map->height);
    } else {
        tile->xPosition = -1;
        tile->yPosition = -1;
    }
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
        init_look_tile(&serv->map, &c[lookIndex], cl->egg->xPosition + i *
            fX, cl->egg->yPosition + i * fY);
        lookIndex++;
        for (int j = 0; j < i; j++) {
            init_look_tile(&serv->map, &c[lookIndex], cl->egg->xPosition + i *
                sX + i * fX, cl->egg->yPosition + i * sY + i * fY);
            lookIndex++;
            init_look_tile(&serv->map, &c[lookIndex], cl->egg->xPosition - i *
                sX + i * fX, cl->egg->yPosition - i * sY + i * fY);
            lookIndex++;
        }
    }
    init_look_tile(&serv->map, &c[lookIndex], -1, -1);
}

static void send_look(poll_manager_t *pm, server_t *serv,
    client_target_t *cl, look_tile_t *lookTiles)
{
    look_response_t *lookResponse = malloc(sizeof(look_response_t));

    lookResponse->map = &serv->map;
    lookResponse->tiles = lookTiles;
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
    egg_t *egg = 0;

    if (!cl->client || !cl->client->egg)
        return 0;
    egg = cl->client->egg;
    totalGridcases = (cl->client->level + 1) * (cl->client->level + 1);
    cases = calloc(totalGridcases + 1, sizeof(look_tile_t));
    fill_look_tiles(cases, serv, cl->client, positions);
    send_look(pm, serv, cl, cases);
    return 1;
}
