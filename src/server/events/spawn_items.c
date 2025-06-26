#include <stdlib.h>
#include <stdio.h>
#include "map.h"
#include "item.h"
#include "event_queue.h"

static void spawn_item(map_t *map, item_type_t item, int howMuch)
{
    int randomX = 0;
    int randomY = 0;
    tile_t *tile = 0;

    for (int i = 0; i < howMuch; i++) {
        randomX = rand() % map->width;
        randomY = rand() % map->height;
        tile = get_tile_at(map, randomX, randomY);
        add_item_at_tile(map, tile, item, 1);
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
        spawn_item(&server->map, i, shouldSpawn - currentItems);
    }
}
