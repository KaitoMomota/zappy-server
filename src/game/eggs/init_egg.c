#include <unistd.h>
#include <stdlib.h>
#include "server.h"
#include <stdio.h>

// Temporary because why not

int hasDone = 0;

void init_egg(egg_t *egg, map_t *map)
{
    egg->socketId = -1;
    if (hasDone == 0) {
        egg->xPosition = 5;
        egg->yPosition = 2;
        egg->direction = RIGHTWARDS;
        hasDone = !hasDone;
    } else {
        egg->xPosition = 10;
        egg->yPosition = 2;
        egg->direction = UPWARDS;
    }
    egg->next = 0;
    egg->prev = 0;
}
