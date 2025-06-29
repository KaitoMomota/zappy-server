#include "commands/suc.h"*
#include <string.h>
#include <stdio.h>

char *suc_serialise(void *)
{
    return strdup("suc\n");
}

