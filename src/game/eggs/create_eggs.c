#include "server.h"

void create_eggs(team_t *team, map_t *map, int howMuch)
{
    if (!team)
        return;
    for (int i = 0; i < howMuch; i++)
        create_egg(team, map);
}
