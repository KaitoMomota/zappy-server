#include <stdio.h>
#include "team.h"
#include "commands/smg.h"

int smg_serialise(void *data, int toWriteIn)
{
    char *message = (char *) data;

    return dprintf(toWriteIn, "%s %s\n", SMG_NAME, message);
}
