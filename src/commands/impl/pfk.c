#include <stdio.h>
#include <stdlib.h>
#include "commands/pfk.h"

char *pfk_serialise(void *data)
{
    client_t *client = (client_t *) data;
    int size = snprintf(NULL, 0, "%s #%d\n", PFK_NAME, client->id);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d\n", PFK_NAME, client->id);
    return response;
}
