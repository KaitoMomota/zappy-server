#include "commands/pnw.h"
#include <stdio.h>

int pnw_serialise(void *data, int toWriteIn)
{
    client_t *client = (client_t *) data;

    if (!client->egg || !client->team)
        return -1;
    return dprintf(toWriteIn, "%s #%d %d %d %d %d %s\n", PNW_NAME, client->id,
        client->egg->xPosition, client->egg->yPosition,
        client->egg->direction + 1, client->level, client->team->teamName);
}
