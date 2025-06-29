#include <string.h>
#include "commands/dead.h"
#include <stdio.h>

char *dead_serialise(void *)
{
    return strdup("dead\n");
}
