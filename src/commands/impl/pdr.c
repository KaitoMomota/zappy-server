#include "commands/pdr.h"
#include <stdio.h>
#include <stdlib.h>

char *pdr_serialise(void *data)
{
    pdr_t *pdr = (pdr_t *) data;
    int size = snprintf(NULL, 0, "%s #%d %d\n", PDR_NAME, pdr->client->id,
        item_to_id(pdr->item));
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d %d\n", PDR_NAME, pdr->client->id,
            item_to_id(pdr->item));
    return response;
}
