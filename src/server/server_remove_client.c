#include "commands/pdi.h"
#include "poll_manager.h"
#include <stdlib.h>

static void inform_gui(server_t *server, poll_manager_t *poll,
    client_t *toRemove)
{
    pdi_t *pdi = malloc(sizeof(pdi_t));

    pdi->playerId = toRemove->id;
    gui_send(poll, server, PDI_ID, pdi);
}

int server_remove_client(server_t *server, poll_manager_t *poll,
    client_t **clients, int socketId)
{
    client_t *toRemove = get_client_by_fd(*clients, socketId);

    if (!toRemove || !remove_client(clients, toRemove))
        return 0;
    if (!poll_remove_client(poll, toRemove))
        return 0;
    if (toRemove->egg)
        delete_egg(server, toRemove->egg);
    if (toRemove != server->gui && toRemove->id != -1)
        inform_gui(server, poll, toRemove);
    if (toRemove == server->gui)
        server->gui = 0;
    if (toRemove->level == 8 && toRemove->team)
        toRemove->team->levelMax--;
    clear_client_events(toRemove);
    return 1;
}
