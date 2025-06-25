#include "server.h"
#include <stdlib.h>

egg_t *create_egg(team_t *team, map_t *map)
{
    egg_t *egg = 0;

    if (!team)
        return 0;
    egg = malloc(sizeof(egg_t));
    init_egg(egg, map);
    if (!team->eggs) {
        team->eggs = egg;
        return egg;
    }
    egg->next = team->eggs;
    team->eggs->prev = egg;
    team->eggs = egg;
    return egg;
}
