#include "commands/ko.h"
#include <stdio.h>

int ko_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", KO_NAME);
}
