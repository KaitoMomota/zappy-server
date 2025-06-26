#include "server.h"
#include <stdlib.h>

static int delete_egg_with_team(team_t *team, egg_t *egg)
{
    if (egg == team->eggs)
        team->eggs = egg->next;
    if (egg->prev)
        egg->prev->next = egg->next;
    if (egg->next)
        egg->next->prev = egg->prev;
    egg->prev = 0;
    egg->next = 0;
    if (egg->socketId == -1)
        team->remainingConnections--;
    free(egg);
    return 1;
}

static int contains_egg(team_t *team, egg_t *egg)
{
    for (egg_t *newEgg = team->eggs; newEgg; newEgg = newEgg->next) {
        if (egg == newEgg)
            return 1;
    }
    return 0;
}

int delete_egg(server_t *server, egg_t *egg)
{
    for (team_t **team = server->teams; *team; team++) {
        if (contains_egg(*team, egg)) {
            delete_egg_with_team(*team, egg);
            return 1;
        }
    }
    return 0;
}
