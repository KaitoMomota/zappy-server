#ifndef MAP_H_
    #define MAP_H_

    #include "item.h"
    #include "client.h"

typedef struct look_tile_s look_tile_t;

struct tile_s {
    int items[ITEM_COUNT];
};
typedef struct tile_s tile_t;

struct map_s {
    int width;
    int height;
    int totalCreatedEggs;
    tile_t *tiles;
    int totalItems[ITEM_COUNT];
};
typedef struct map_s map_t;

void init_map(map_t *map);
void init_tile(tile_t *tile);
void create_map(map_t *map, int width, int height);

tile_t *get_tile_at(map_t *map, unsigned int x, unsigned int y);
void add_item_at_tile(map_t *map, tile_t *tile, enum ItemType itemType,
    int howMuch);
void remove_item_at_tile(map_t *map, tile_t *tile, enum ItemType itemType,
    int howMuch);
void set_item_at_tile(map_t *map, tile_t *tile, enum ItemType itemType,
    int howMuch);
int has_item_at_tile(tile_t *tile, item_type_t itemType);
int get_item_count_at_tile(tile_t *tile, item_type_t itemType);

char *tile_to_string(tile_t *tile, client_t *clients, int x, int y);
int calculate_tile_string_length(tile_t *tile, client_t *client, int x,
    int y);

char *tiles_to_string(tile_t **tiles, int size, client_t *clients,
    look_tile_t *data);
int calculate_tiles_string_length(tile_t **tiles, int size, client_t *clients,
    look_tile_t *data);

tile_t *get_player_tile(map_t *map, client_t *client);

#endif /* !MAP_H_ */
