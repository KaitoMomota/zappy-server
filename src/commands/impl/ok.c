#include "commands/ok.h"
#include <string.h>
#include <stdio.h>

char *ok_serialise(void *)
{
    return strdup("ok\n");
}
