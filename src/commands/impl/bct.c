#include "utilitary.h"
#include "commands/bct.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *bct_serialise(void *data)
{
    bct_response_t *response = (bct_response_t *) data;
    int size = snprintf(NULL, 0, "%s %d %d %d %d %d %d %d %d %d\n", BCT_NAME,
        response->xPosition, response->yPosition,
        response->tile->items[FOOD], response->tile->items[LINEMATE],
        response->tile->items[DERAUMERE], response->tile->items[SIBUR],
        response->tile->items[MENDIANE], response->tile->items[PHIRAS],
        response->tile->items[THYSTAME]);
    char *rsp = calloc(size + 1, sizeof(char));

    snprintf(rsp, size + 1, "%s %d %d %d %d %d %d %d %d %d\n", BCT_NAME,
        response->xPosition, response->yPosition,
        response->tile->items[FOOD], response->tile->items[LINEMATE],
        response->tile->items[DERAUMERE], response->tile->items[SIBUR],
        response->tile->items[MENDIANE], response->tile->items[PHIRAS],
        response->tile->items[THYSTAME]);
    return rsp;
}

int bct_unserialise(char **command, void **data)
{
    bct_t *bct = 0;

    if (get_argc(command) != 3)
        return 0;
    if (!is_str_num(command[1]) || !is_str_num(command[2]) ||
        strcmp(command[0], BCT_NAME))
        return 0;
    bct = malloc(sizeof(bct_t));
    bct->xPosition = atoi(command[1]);
    bct->yPosition = atoi(command[2]);
    *data = bct;
    return 1;
}

int bct_execute(void *data, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    bct_t *bct = (bct_t *) data;
    tile_t *tile = 0;
    bct_response_t *response = 0;

    if (bct->xPosition >= server->map.width ||
        bct->yPosition >= server->map.height)
        return 0;
    tile = get_tile_at(&server->map, bct->xPosition, bct->yPosition);
    if (!tile)
        return 0;
    response = malloc(sizeof(bct_response_t));
    response->tile = tile;
    response->xPosition = bct->xPosition;
    response->yPosition = bct->yPosition;
    client_send(pm, target->client, BCT_ID, response);
    return 1;
}
