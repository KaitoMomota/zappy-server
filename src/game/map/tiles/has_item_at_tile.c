#include "map.h"

int has_item_at_tile(tile_t *tile, item_type_t itemType)
{
    return tile->items[itemType] != 0;
}
