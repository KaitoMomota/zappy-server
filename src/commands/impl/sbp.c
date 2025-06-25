#include "commands/sbp.h"
#include <stdio.h>

int sbp_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", SBP_NAME);
}
