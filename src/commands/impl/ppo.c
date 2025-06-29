#include "utilitary.h"
#include "commands/ppo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *ppo_serialise(void *data)
{
    client_t *client = (client_t *) data;
    int size = -1;
    char *result = 0;

    if (!client->egg || !client->team)
        return 0;
    size = snprintf(NULL, 0, "%s #%d %d %d %d\n", PPO_NAME, client->id,
        client->egg->xPosition, client->egg->yPosition,
        client->egg->direction + 1);
    result = calloc(size + 1, sizeof(char));
    snprintf(result, size + 1, "%s #%d %d %d %d\n", PPO_NAME, client->id,
            client->egg->xPosition, client->egg->yPosition,
            client->egg->direction + 1);
    return result;
}

int ppo_unserialise(char **command, void **data)
{
    ppo_target_t *target = 0;

    if (!strcmp(command[0], PPO_NAME) && get_argc(command) == 2 &&
        is_str_num(command[1])) {
        target = malloc(sizeof(ppo_target_t));
        target->id = atoi(command[1]);
        *data = target;
        return 1;
    }
    return 0;
}

int ppo_execute(void *data, poll_manager_t *pm, server_t *serv,
    client_target_t *cl)
{
    ppo_target_t *target = (ppo_target_t *) data;

    (void) serv;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client->id == target->id) {
            client_send(pm, cl->client, PPO_ID, client);
            return 1;
        }
    }
    return 0;
}
