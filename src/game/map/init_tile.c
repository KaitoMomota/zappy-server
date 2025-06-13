#include <string.h>
#include "map.h"

void init_tile(tile_t *tile)
{
    memset(tile->items, 0, sizeof(int) * ITEM_COUNT);
}
