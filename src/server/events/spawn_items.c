#include <stdlib.h>
#include <stdio.h>
#include "map.h"
#include "commands/bct.h"
#include "item.h"
#include "event_queue.h"

static void spawn_item(server_t *server, poll_manager_t *pm,
    item_type_t item, int howMuch)
{
    int randomX = 0;
    int randomY = 0;
    tile_t *tile = 0;
    bct_response_t *response = 0;

    for (int i = 0; i < howMuch; i++) {
        randomX = rand() % server->map.width;
        randomY = rand() % server->map.height;
        tile = get_tile_at(&server->map, randomX, randomY);
        add_item_at_tile(&server->map, tile, item, 1);
        if (!server->gui)
            continue;
        response = malloc(sizeof(bct_response_t));
        response->xPosition = randomX;
        response->yPosition = randomY;
        response->tile = tile;
        gui_send(pm, server, BCT_ID, response);
    }
}

void spawn_items(event_data_t *data, poll_manager_t *pm, server_t *server,
    client_t **clients)
{
    int currentItems = 0;
    int shouldSpawn = 0;

    (void) data;
    (void) pm;
    (void) clients;
    for (int i = 0; i < ITEM_COUNT; i++) {
        currentItems = server->map.totalItems[i];
        shouldSpawn = server->map.width * server->map.height *
            get_item_density(i);
        if (shouldSpawn < 0)
            continue;
        spawn_item(server, pm, i, shouldSpawn - currentItems);
    }
}
