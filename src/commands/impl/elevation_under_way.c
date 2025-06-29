#include "commands/incantation.h"
#include <string.h>
#include <stdio.h>

char *elevation_under_way_serialise(void *)
{
    return strdup(ELEVATION_UNDER_WAY);
}
