#include <string.h>
#include <stdio.h>
#include "item_definition.h"
#include "utilitary.h"
#include "commands/set.h"

int set_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", SET_NAME);
}

int set_unserialise(char **str, void **data)
{
    if (strcmp(str[0], SET_NAME))
        return 0;
    *data = get_argc(str) == 2 ? strdup(str[1]) : 0;
    return 1;
}

int set_execute(void *data, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    char *toSeek = 0;
    int itemIndex = 0;
    tile_t *pTile = 0;

    if (!data)
        return 0;
    toSeek = data;
    itemIndex = get_item_index_by_name(toSeek);
    if (itemIndex == -1)
        return 0;
    pTile = get_player_tile(&server->map, cl->client);
    if (!pTile || !has_in_inventory(cl->client, items[itemIndex].item_type, 1))
        return 0;
    remove_from_inventory(cl->client, items[itemIndex].item_type, 1);
    add_item_at_tile(&server->map, pTile, items[itemIndex].item_type, 1);
    client_send(pm, cl->client, OK_ID, 0);
    return 1;
}
