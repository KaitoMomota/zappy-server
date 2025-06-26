#include <stdio.h>
#include <string.h>
#include "commands/inventory.h"

int inventory_serialise(void *data, int toWriteIn)
{
    client_t *client = (client_t *) data;

    return dprintf(toWriteIn,
        "[%s %d, %s %d, %s %d, %s %d, %s %d, %s %d, %s %d]\n",
        "food", client->inventory[FOOD],
        "linemate", client->inventory[LINEMATE],
        "deraumere", client->inventory[DERAUMERE],
        "sibur", client->inventory[SIBUR],
        "mendiane", client->inventory[MENDIANE],
        "phiras", client->inventory[PHIRAS],
        "thystame", client->inventory[THYSTAME]);
}

int inventory_unserialise(char **command, void **)
{
    return !strcmp(command[0], INVENTORY_NAME);
}

int inventory_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    (void) server;
    client_send(pm, cl->client, INVENTORY_ID, cl->client);
    return 1;
}
