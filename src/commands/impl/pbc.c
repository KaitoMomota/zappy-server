#include "commands/pbc.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char *pbc_serialise(void *data)
{
    pbc_t *pbc = (pbc_t *) data;
    int size =  snprintf(NULL, 0, "%s #%d %s\n", PBC_NAME, pbc->emitter->id,
        pbc->message);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d %s\n", PBC_NAME, pbc->emitter->id,
            pbc->message);
    return response;
}
