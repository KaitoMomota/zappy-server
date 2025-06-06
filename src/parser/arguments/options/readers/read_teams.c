#include "zappy_arguments.h"

int read_teams(zappy_args_t *parser, char **args)
{
    int teamCount = 0;

    if (!args || !(*args) || is_option(*args))
        return 0;
    parser->firstTeam = *args;
    args++;
    teamCount++;
    while (*args && !is_option(*args)) {
        args++;
        teamCount++;
    }
    parser->lastTeam = *args ? *args : parser->firstTeam;
    return teamCount;
}
