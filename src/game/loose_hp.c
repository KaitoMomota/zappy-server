
#include "event_queue.h"
#include "commands/pin.h"
#include <stdlib.h>

static void inform_gui(server_t *server, poll_manager_t *pm, client_t *client)
{
    gui_send(pm, server, PIN_ID, client);
}

void loose_hp(event_data_t *data, poll_manager_t *pm, server_t *server,
    client_t **clients)
{
    client_t *client = data->data;

    (void) clients;
    if (client->inventory[FOOD] <= 0) {
        kill_player(pm, client);
        return;
    }
    remove_from_inventory(client, FOOD, 1);
    inform_gui(server, pm, client);
}
