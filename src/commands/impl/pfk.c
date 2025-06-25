#include <stdio.h>
#include "commands/pfk.h"

int pfk_serialise(void *data, int toWriteIn)
{
    client_t *client = (client_t *) data;

    return dprintf(toWriteIn, "%s #%d\n", PFK_NAME, client->id);
}
