#include "utilitary.h"
#include "map.h"

void remove_item_at_tile(map_t *map, tile_t *tile, item_type_t itemType,
    int howMuch)
{
    tile->items[itemType] -= MAX(howMuch, 0);
    map->totalItems[itemType] -= MAX(howMuch, 0);
}
