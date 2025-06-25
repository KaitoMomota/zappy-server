#include <string.h>
#include "map.h"

void init_map(map_t *map)
{
    map->width = 0;
    map->height = 0;
    map->tiles = 0;
    map->totalCreatedEggs = 0;
    memset(map->totalItems, 0, sizeof(int) * ITEM_COUNT);
}
