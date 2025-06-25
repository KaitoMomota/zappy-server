#include <stdlib.h>
#include "commands/edi.h"
#include "poll_manager.h"
#include "server.h"

void delete_non_affiliated_eggs_at(server_t *server, team_t *team,
    int positions[2], poll_manager_t *pm)
{
    int xPosition = positions[0];
    int yPosition = positions[1];
    edi_t *edi = 0;
    egg_t *egg = team->eggs;
    egg_t *toRemove = 0;

    while (egg) {
        toRemove = egg;
        egg = egg->next;
        if (toRemove->xPosition == xPosition &&
            toRemove->yPosition == yPosition &&
            toRemove->socketId == -1) {
            edi = malloc(sizeof(edi_t));
            edi->eggId = toRemove->eggId;
            delete_egg(server, toRemove);
            gui_send(pm, server, EDI_ID, edi);
        }
    }
}
