#include "commands/pbc.h"
#include <stdio.h>

int pbc_serialise(void *data, int toWriteIn)
{
    pbc_t *pbc = (pbc_t *) data;

    return dprintf(toWriteIn,
        "%s #%d %s\n", PBC_NAME, pbc->emitter->id, pbc->message);
}
