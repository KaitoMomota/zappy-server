#include "poll_manager.h"
#include "command.h"
#include "commands/look.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int look_serialise(void *data, int toWriteIn)
{
    int *toLookAt = data;

    for (int id = *toLookAt; id != -1; toLookAt++) {
        printf("Looking at: %d\n", id);
    }
    return dprintf(toWriteIn, "%s\n", "Look at console");
}

int look_unserialise(char **command, void **)
{
    return !strcmp(command[0], LOOK_NAME);
}

static void init_look_tile(look_tile_t *tile, int x, int y)
{
    tile->xPosition = x;
    tile->yPosition = y;
}

int look_execute(void *data, poll_manager_t *, server_t *, client_target_t *cl)
{
    look_tile_t *cases = 0;
    int totalGridcases = 0;
    int lookIndex = 0;
    int positions[DIRECTION_COUNT][4] = {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    egg_t *egg = 0;

    if (!cl->client || !cl->client->egg)
        return;
    egg = cl->client->egg;
    totalGridcases = (cl->client->level + 1) * (cl->client->level + 1);
    cases = calloc(totalGridcases + 1, sizeof(look_tile_t));
    for (int i = 0; i <= cl->client->level; i++) {
        init_look_tile(&cases[lookIndex], egg->xPosition + i * positions[egg->
            direction][2], egg->yPosition + i * positions[egg->direction][3]);
        lookIndex++;
        for (int j = 0; j < i; j++) {
            init_look_tile(&cases[lookIndex], egg->xPosition + i * positions[
                egg->xPosition][0], egg->yPosition + i *
                positions[egg->direction][1]);
            lookIndex++;
            init_look_tile(&cases[lookIndex], egg->xPosition - i * positions[
                egg->xPosition][0], egg->yPosition - i * positions[egg->direction][1]);
            lookIndex++;
        }
    }
    init_look_tile(&cases[lookIndex], -1, -1);
    return cases;
}
