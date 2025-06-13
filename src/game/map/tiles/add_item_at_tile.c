#include <stdio.h>
#include "map.h"

void add_item_at_tile(map_t *map, tile_t *tile, item_type_t itemType,
    int howMuch)
{
    tile->items[itemType] += howMuch;
    map->totalItems[itemType] += howMuch;
}
