#include <stdio.h>
#include "commands/pex.h"

int pex_serialise(void *data, int toWriteIn)
{
    client_t *pusher = (client_t *) data;

    return dprintf(toWriteIn, "%s #%d\n", PEX_NAME, pusher->id);
}
