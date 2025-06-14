#include "commands/ok.h"
#include <stdio.h>

int ok_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", OK_NAME);
}
