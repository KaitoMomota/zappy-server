#include "commands/ebo.h"
#include <stdlib.h>
#include <stdio.h>

char *ebo_serialise(void *data)
{
    egg_t *egg = (egg_t *) data;
    int size = snprintf(NULL, 0, "%s #%d\n", EBO_NAME, egg->eggId);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d\n", EBO_NAME, egg->eggId);
    return response;
}
