#include "commands/sbp.h"
#include <stdio.h>
#include <string.h>

char *sbp_serialise(void *)
{
    return strdup("sbp\n");
}
