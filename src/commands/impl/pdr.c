#include "commands/pdr.h"
#include <stdio.h>

static int convert_item_type(item_type_t itemType)
{
    switch (itemType) {
        case FOOD:
            return 0;
        case LINEMATE:
            return 1;
        case DERAUMERE:
            return 2;
        case SIBUR:
            return 3;
        case MENDIANE:
            return 4;
        case PHIRAS:
            return 5;
        case THYSTAME:
            return 6;
    }
}

int pdr_serialise(void *data, int toWriteIn)
{
    pdr_t *pdr = (pdr_t *) data;

    return dprintf(toWriteIn, "%s #%d %d\n", PDR_NAME, pdr->client->id,
        convert_item_type(pdr->item));
}
