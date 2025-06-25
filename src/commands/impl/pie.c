#include <stdio.h>
#include "commands/incantation.h"
#include "commands/pie.h"

int pie_serialise(void *data, int toWriteIn)
{
    pie_t *result = (pie_t *) data;

    return dprintf(toWriteIn, "%s %d %d %d\n", PIE_NAME,
        result->xPosition, result->yPosition,
        result->result);
}
