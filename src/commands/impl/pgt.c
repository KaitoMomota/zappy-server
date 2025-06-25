#include <stdio.h>
#include "commands/pgt.h"

int pgt_serialise(void *data, int toWriteIn)
{
    pgt_t *pgt = (pgt_t *) data;

    return dprintf(toWriteIn, "%s #%d %d\n", PGT_NAME, pgt->client->id,
        item_to_id(pgt->item));
}
