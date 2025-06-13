#include "map.h"

void set_item_at_tile(map_t *map, tile_t *tile, item_type_t itemType,
    int howMuch)
{
    int currentNumber = tile->items[itemType];

    tile->items[itemType] = howMuch;
    map->totalItems[itemType] += howMuch - currentNumber;
}
