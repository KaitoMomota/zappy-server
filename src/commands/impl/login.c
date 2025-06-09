#include "poll_manager.h"
#include "command.h"
#include "commands/login_details.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

login_info_t *create_login_info(server_t *server)
{
    login_info_t *info = malloc(sizeof(login_info_t));

    info->clientNum = 0;
    info->x = server->map.width;
    info->y = server->map.height;
    return info;
}

int login_serialise(void *data, int toWriteIn)
{
    login_info_t *map = (login_info_t *) data;

    return dprintf(toWriteIn, "%d\n%d %d\n", map->clientNum, map->x, map->y);
}

int login_unserialise(char **commandLine, void *)
{
    return !strcmp(commandLine[0], LOGIN_NAME);
}
