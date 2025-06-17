#include "server.h"

int has_non_affiliated_egg_at(team_t *team, int xPosition, int yPosition)
{
    for (egg_t *egg = team->eggs; egg; egg = egg->next) {
        if (egg->xPosition == xPosition && egg->yPosition == yPosition 
            && egg->socketId == -1)
            return 1;
    }
    return 0;
}
