#include "commands/edi.h"
#include <stdio.h>

int edi_serialise(void *data, int toWriteIn)
{
    edi_t *edi = (edi_t *) data;

    return dprintf(toWriteIn, "%s #%d\n", EDI_NAME, edi->eggId);
}
