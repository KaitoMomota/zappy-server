#include "commands/suc.h"
#include <stdio.h>

int suc_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", SUC_NAME);
}
