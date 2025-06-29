#include <stdio.h>
#include <stdlib.h>
#include "commands/pgt.h"

char *pgt_serialise(void *data)
{
    pgt_t *pgt = (pgt_t *) data;
    int size = snprintf(NULL, 0, "%s #%d %d\n", PGT_NAME, pgt->client->id,
        item_to_id(pgt->item));
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d %d\n", PGT_NAME, pgt->client->id,
            item_to_id(pgt->item));
    return response;
}
