#include "utilitary.h"
#include "map.h"

void remove_item_at_tile(map_t *map, tile_t *tile, item_type_t itemType,
    int howMuch)
{
    int available = tile->items[itemType];
    int toRemove = (howMuch > available) ? available : howMuch;

    tile->items[itemType] -= toRemove;
    map->totalItems[itemType] -= toRemove;
}
