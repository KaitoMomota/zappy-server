#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands/inventory.h"

char *inventory_serialise(void *data)
{
    client_t *client = (client_t *) data;
    int size = snprintf(NULL, 0,
        "[%s %d, %s %d, %s %d, %s %d, %s %d, %s %d, %s %d]\n",
        "food", client->inventory[FOOD], "linemate",
        client->inventory[LINEMATE], "deraumere",
        client->inventory[DERAUMERE], "sibur",
        client->inventory[SIBUR], "mendiane",
        client->inventory[MENDIANE], "phiras",
        client->inventory[PHIRAS], "thystame", client->inventory[THYSTAME]);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1,
            "[%s %d, %s %d, %s %d, %s %d, %s %d, %s %d, %s %d]\n",
            "food", client->inventory[FOOD],
            "linemate", client->inventory[LINEMATE],
            "deraumere", client->inventory[DERAUMERE],
            "sibur", client->inventory[SIBUR],
            "mendiane", client->inventory[MENDIANE],
            "phiras", client->inventory[PHIRAS],
            "thystame", client->inventory[THYSTAME]);
    return response;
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
