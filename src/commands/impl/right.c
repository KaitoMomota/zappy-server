#include "poll_manager.h"
#include "command.h"
#include "commands/right.h"
#include <stdio.h>
#include <string.h>

int right_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", RIGHT_NAME);
}

int right_unserialise(char **commandLine, void **)
{
    return !strcmp(commandLine[0], RIGHT_NAME);
}

int right_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    client_t *client = cl->client;

    client->egg->direction = (client->egg->direction + 1) % DIRECTION_COUNT;
    printf("Client Position: (%d:%d)\n", cl->client->egg->xPosition,
        cl->client->egg->yPosition);
    printf("New Client Direction: (%d)\n", cl->client->egg->direction);
    client_send(pm, client, OK_ID, 0);
    gui_send(pm, server, PPO_ID, client);
    return 1;
}
