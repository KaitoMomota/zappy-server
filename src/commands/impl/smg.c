#include <stdio.h>
#include "team.h"
#include "commands/smg.h"
#include <stdlib.h>

char *smg_serialise(void *data)
{
    char *message = (char *) data;
    int size = snprintf(NULL, 0, "%s %s\n", SMG_NAME, message);
    char *result = calloc(size + 1, sizeof(char));

    snprintf(result, size + 1, "%s %s\n", SMG_NAME, message);
    return result;
}
