#include <stdio.h>
#include "team.h"
#include "commands/seg.h"

int seg_serialise(void *data, int toWriteIn)
{
    team_t *winningTeam = (team_t *) data;

    return dprintf(toWriteIn, "%s %s\n", SEG_NAME, winningTeam->teamName);
}
