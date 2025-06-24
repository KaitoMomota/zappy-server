#include "commands/mct.h"
#include <string.h>
#include <stdio.h>

int mct_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", MCT_NAME);
}

int mct_unserialise(char **command, void **)
{
    return !strcmp(command[0], MCT_NAME);
}

int mct_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    bct_t bct;

    for (int i = 0; i < server->map.width; i++) {
        for (int j = 0; j < server->map.height; j++) {
            bct.xPosition = i;
            bct.yPosition = j;
            bct_execute(&bct, pm, server, target);
        }
    }
    return 1;
}
