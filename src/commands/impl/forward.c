#include "poll_manager.h"
#include "command.h"
#include "commands/forward.h"
#include <stdio.h>
#include <string.h>

int forward_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", FORWARD_NAME);
}

int forward_unserialise(char **commandLine, void **)
{
    return !strcmp(commandLine[0], FORWARD_NAME);
}

int forward_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    client_t *client = cl->client;

    if (client->egg && client->egg->direction == UPWARDS)
        client->egg->yPosition = client->egg->yPosition == 0 ?
            server->map.height - 1 : client->egg->yPosition - 1;
    if (client->egg && client->egg->direction == BACKWARDS)
        client->egg->yPosition = (client->egg->yPosition + 1) %
            server->map.height;
    if (client->egg && client->egg->direction == RIGHTWARDS)
        client->egg->xPosition = (client->egg->xPosition + 1) %
            server->map.width;
    if (client->egg && client->egg->direction == LEFTWARDS)
        client->egg->xPosition = client->egg->xPosition == 0 ?
            server->map.width - 1 : client->egg->xPosition - 1;
    printf("Client Position: (%d:%d)\n", cl->client->egg->xPosition,
        cl->client->egg->yPosition);
    printf("Client Direction: (%d)\n", cl->client->egg->direction);
    client_send(pm, client, OK_ID, 0);
    gui_send(pm, server, PPO_ID, client);
    return 1;
}
