#include <stdio.h>
#include <stdlib.h>
#include "commands/incantation.h"
#include "commands/pie.h"

char *pie_serialise(void *data)
{
    pie_t *result = (pie_t *) data;
    int size = snprintf(NULL, 0, "%s %d %d %d\n", PIE_NAME,
        result->xPosition, result->yPosition,
        result->result);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s %d %d %d\n", PIE_NAME,
            result->xPosition, result->yPosition,
            result->result);
    return response;
}
