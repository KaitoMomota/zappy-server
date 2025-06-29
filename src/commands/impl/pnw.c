#include "commands/pnw.h"
#include <stdlib.h>
#include <stdio.h>

char *pnw_serialise(void *data)
{
    client_t *client = (client_t *) data;
    int size = -1;
    char *response = 0;

    if (!client->egg || !client->team)
        return 0;
    size = snprintf(NULL, 0, "%s #%d %d %d %d %d %s\n", PNW_NAME, client->id,
            client->egg->xPosition, client->egg->yPosition,
            client->egg->direction + 1, client->level, client->team->teamName);
    response = calloc(size + 1, sizeof(char));
    snprintf(response, size + 1, "%s #%d %d %d %d %d %s\n", PNW_NAME,
            client->id, client->egg->xPosition, client->egg->yPosition,
            client->egg->direction + 1, client->level,
            client->team->teamName);
    return response;
}
