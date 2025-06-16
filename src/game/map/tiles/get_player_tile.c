#include "map.h"
#include "client.h"

tile_t *get_player_tile(map_t *map, client_t *client)
{
    if (!map || !client || !client->egg)
        return 0;
    return get_tile_at(map, client->egg->xPosition, client->egg->yPosition);
}
