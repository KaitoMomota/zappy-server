#include "commands/forward.h"
#include <string.h>

char *forward_serialise(void *)
{
    return strdup(FORWARD_NAME);
}

int forward_unserialise(char **commandLine, void *)
{
    return !strcmp(commandLine[0], FORWARD_NAME);
}

int forward_execute(void *, poll_manager_t *, server_t *, client_target_t *)
{
    printf("%s\n", "Forward executed !");
    return 1;
}
