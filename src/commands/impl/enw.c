#include <stdio.h>
#include <stdlib.h>
#include "commands/enw.h"

char *enw_serialise(void *data)
{
    enw_t *enw = (enw_t *) data;
    int size = snprintf(NULL, 0, "%s #%d #%d %d %d\n", ENW_NAME,
        enw->egg->eggId, enw->playerId, enw->egg->xPosition,
        enw->egg->yPosition);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d #%d %d %d\n", ENW_NAME,
        enw->egg->eggId, enw->playerId, enw->egg->xPosition,
        enw->egg->yPosition);
    return response;
}
