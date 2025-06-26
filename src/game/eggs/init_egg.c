#include <unistd.h>
#include <stdlib.h>
#include "server.h"
#include <stdio.h>

void init_egg(egg_t *egg, map_t *map)
{
    egg->socketId = -1;
    egg->xPosition = rand() % map->width;
    egg->yPosition = rand() % map->height;
    egg->direction = rand() % DIRECTION_COUNT;
    egg->eggId = map->totalCreatedEggs;
    egg->next = 0;
    egg->prev = 0;
    map->totalCreatedEggs++;
    printf("[*] Egg [%d] at [%d %d] with direction [%d] !\n",
        egg->eggId, egg->xPosition, egg->yPosition, egg->direction);
}
