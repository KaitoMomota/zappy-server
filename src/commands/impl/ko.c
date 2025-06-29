#include <string.h>
#include "commands/ko.h"
#include <stdio.h>

char *ko_serialise(void *)
{
    return strdup("ko\n");
}
