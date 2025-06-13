#include "poll_manager.h"
#include "command.h"
#include "commands/forward.h"
#include <stdio.h>
#include <string.h>

int forward_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", FORWARD_NAME);
}

int forward_unserialise(char **commandLine, void *)
{
    return !strcmp(commandLine[0], FORWARD_NAME);
}

int forward_execute(void *, poll_manager_t *pm, server_t *,
    client_target_t *cl)
{
    printf("%s\n", "[*] Forward executed !");
    printf("Client Position: (%d:%d)\n", cl->client->egg->xPosition,
        cl->client->egg->yPosition);
    printf("Client Direction: (%d)\n", cl->client->egg->direction);
    return 1;
}
