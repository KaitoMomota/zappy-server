#include "utilitary.h"
#include "commands/pin.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int pin_serialise(void *data, int toWriteIn)
{
    client_t *client = (client_t *) data;

    if (!client->egg || !client->team)
        return -1;
    return dprintf(toWriteIn, "%s #%d %d %d %d %d %d %d %d %d %d\n", PIN_NAME,
        client->id,
        client->egg->xPosition,
        client->egg->yPosition,
        client->inventory[FOOD],
        client->inventory[LINEMATE],
        client->inventory[DERAUMERE],
        client->inventory[SIBUR],
        client->inventory[MENDIANE],
        client->inventory[PHIRAS],
        client->inventory[THYSTAME]);
}

int pin_unserialise(char **command, void **data)
{
    pin_target_t *target = 0;

    if (!strcmp(command[0], PIN_NAME) && get_argc(command) == 2 &&
        is_str_num(command[1])) {
        target = malloc(sizeof(pin_target_t));
        target->id = atoi(command[1]);
        *data = target;
        return 1;
    }
    return 0;
}

int pin_execute(void *data, poll_manager_t *pm, server_t *serv,
    client_target_t *cl)
{
    pin_target_t *target = (pin_target_t *) data;

    (void) serv;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client->id == target->id) {
            client_send(pm, cl->client, PIN_ID, client);
            return 1;
        }
    }
    return 0;
}
