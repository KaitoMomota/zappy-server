#include "commands/pdr.h"
#include <stdio.h>

int pdr_serialise(void *data, int toWriteIn)
{
    pdr_t *pdr = (pdr_t *) data;

    return dprintf(toWriteIn, "%s #%d %d\n", PDR_NAME, pdr->client->id,
        item_to_id(pdr->item));
}
