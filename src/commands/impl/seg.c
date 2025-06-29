#include <stdio.h>
#include <stdlib.h>
#include "team.h"
#include "commands/seg.h"

char *seg_serialise(void *data)
{
    team_t *winningTeam = (team_t *) data;
    int size = snprintf(NULL, 0, "%s %s\n", SEG_NAME, winningTeam->teamName);
    char *result = calloc(size + 1, sizeof(char));

    snprintf(result, size + 1, "%s %s\n", SEG_NAME, winningTeam->teamName);
    return result;
}
