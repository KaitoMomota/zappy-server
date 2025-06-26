#include <stdlib.h>
#include "utilitary.h"
#include "server.h"

void init_teams(server_t *server, char **teamsName, int connectionNumber)
{
    int i = 0;

    server->teams = calloc(get_argc(teamsName) + 1, sizeof(team_t *));
    for (; teamsName[i]; i++) {
        server->teams[i] = malloc(sizeof(team_t));
        server->teams[i]->remainingConnections = connectionNumber;
        server->teams[i]->teamName = teamsName[i];
        server->teams[i]->eggs = 0;
        server->teams[i]->levelMax = 0;
        create_eggs(server->teams[i], &server->map, connectionNumber);
    }
}
