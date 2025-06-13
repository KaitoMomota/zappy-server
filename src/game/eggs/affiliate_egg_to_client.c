#include "client.h"
#include "team.h"

int affiliate_egg_to_client(team_t *team, client_t *client)
{
    for (egg_t *egg = team->eggs; egg; egg = egg->next) {
        if (egg->socketId == -1) {
            client->egg = egg;
            return 1;
        }
    }
    return 0;
}
