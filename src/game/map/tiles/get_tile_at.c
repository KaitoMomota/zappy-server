#include "map.h"

tile_t *get_tile_at(map_t *map, unsigned int x, unsigned int y)
{
    if ((int) x >= map->width || (int) y >= map->height)
        return 0;
    return &map->tiles[map->width * y + x];
}
