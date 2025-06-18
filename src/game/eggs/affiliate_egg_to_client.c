#include "client.h"
#include "team.h"

int affiliate_egg_to_client(team_t *team, client_t *client)
{
    for (egg_t *egg = team->eggs; egg; egg = egg->next) {
        if (egg->socketId == -1) {
            printf("Position: %d %d\n", egg->xPosition, egg->yPosition);
            client->egg = egg;
            return 1;
        }
    }
    return 0;
}
