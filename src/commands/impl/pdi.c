#include <stdio.h>
#include <stdlib.h>
#include "commands/pdi.h"

char *pdi_serialise(void *data)
{
    pdi_t *pdi = (pdi_t *) data;
    int size = snprintf(NULL, 0, "%s #%d\n", PDI_NAME, pdi->playerId);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d\n", PDI_NAME, pdi->playerId);
    return response;
}
