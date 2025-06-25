#include <stdio.h>
#include "commands/pdi.h"

int pdi_serialise(void *data, int toWriteIn)
{
    pdi_t *pdi = (pdi_t *) data;

    return dprintf(toWriteIn, "%s #%d\n", PDI_NAME, pdi->playerId);
}
