#include "server.h"

void delete_non_affiliated_eggs_at(server_t *server, team_t *team,
    int xPosition, int yPosition)
{
    for (egg_t *egg = team->eggs; egg; egg = egg->next) {
        if (egg->xPosition == xPosition && egg->yPosition == yPosition)
            delete_egg(server, egg);
    }
}
