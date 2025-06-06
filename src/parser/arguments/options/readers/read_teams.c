#include <stdlib.h>
#include "zappy_arguments.h"
#include <string.h>

static int count_teams(char **args)
{
    int i = 0;

    while (*args && !is_option(*args)) {
        i++;
        args++;
    }
    return i;
}

int read_teams(zappy_args_t *parser, char **args)
{
    int teamCount = 0;
    char **teams = 0;

    if (!args || !(*args) || is_option(*args))
        return 0;
    teams = calloc(count_teams(args) + 1, sizeof(char *));
    while (*args && !is_option(*args)) {
        teams[teamCount] = strdup(*args);
        args++;
        teamCount++;
    }
    parser->teams = teams;
    return teamCount;
}
