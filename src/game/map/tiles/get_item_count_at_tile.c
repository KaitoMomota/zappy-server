#include "map.h"
#include "client.h"

int get_item_count_at_tile(tile_t *tile, item_type_t itemType)
{
    return tile->items[itemType];
}
