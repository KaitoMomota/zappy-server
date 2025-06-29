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

char *login_serialise(void *data)
{
    login_info_t *map = (login_info_t *) data;
    int size = snprintf(NULL, 0, "%d\n%d %d\n", map->clientNum, map->x,
        map->y);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%d\n%d %d\n", map->clientNum, map->x,
        map->y);
    return response;
}
