#include "poll_manager.h"
#include "command.h"
#include "commands/welcome.h"
#include <stdio.h>
#include <string.h>

char *welcome_serialise(void *)
{
    return strdup("WELCOME\n");
}
