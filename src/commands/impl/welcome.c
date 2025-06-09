#include "poll_manager.h"
#include "command.h"
#include "commands/welcome.h"
#include <stdio.h>
#include <string.h>

int welcome_serialise(void *, int toWriteIn)
{
    return dprintf(toWriteIn, "%s\n", WELCOME_NAME);
}

int welcome_unserialise(char **commandLine, void *)
{
    return !strcmp(commandLine[0], WELCOME_NAME);
}
