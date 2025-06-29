#include <stdio.h>
#include <stdlib.h>
#include "commands/pex.h"

char *pex_serialise(void *data)
{
    client_t *pusher = (client_t *) data;
    int size = snprintf(NULL, 0, "%s #%d\n", PEX_NAME, pusher->id);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d\n", PEX_NAME, pusher->id);
    return response;
}
