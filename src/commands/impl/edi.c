#include "commands/edi.h"
#include <stdio.h>
#include <stdlib.h>

char *edi_serialise(void *data)
{
    edi_t *edi = (edi_t *) data;
    int size = snprintf(NULL, 0, "%s #%d\n", EDI_NAME, edi->eggId);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d\n", EDI_NAME, edi->eggId);
    return response;
}
