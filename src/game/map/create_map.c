#include <stdlib.h>
#include <unistd.h>
#include "map.h"

void create_map(map_t *map, int width, int height)
{
    map->width = width;
    map->height = height;
    map->tiles = malloc(sizeof(tile_t) * width * height);
    for (int i = 0; i < width * height; i++)
        init_tile(&map->tiles[i]);
}
