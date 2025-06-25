#include <stdio.h>
#include "commands/enw.h"

int enw_serialise(void *data, int toWriteIn)
{
    enw_t *enw = (enw_t *) data;

    return dprintf(toWriteIn, "%s #%d #%d %d %d\n", ENW_NAME, enw->egg->eggId,
        enw->playerId, enw->egg->xPosition, enw->egg->yPosition);
}
