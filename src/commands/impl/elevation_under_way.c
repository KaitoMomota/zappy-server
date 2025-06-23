#include "commands/incantation.h"
#include <stdio.h>

int elevation_under_way_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", ELEVATION_UNDER_WAY);
}
