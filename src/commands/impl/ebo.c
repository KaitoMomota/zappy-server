#include "commands/ebo.h"
#include <stdio.h>

int ebo_serialise(void *data, int toWriteIn)
{
    egg_t *egg = (egg_t *) data;

    return dprintf(toWriteIn, "%s #%d\n", EBO_NAME, egg->eggId);
}
