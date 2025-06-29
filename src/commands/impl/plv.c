#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "commands/plv.h"
#include "utilitary.h"

char *plv_serialise(void *data)
{
    client_t *client = (client_t *) data;
    int size = snprintf(NULL, 0, "%s #%d %d\n", PLV_NAME, client->id,
        client->level);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s #%d %d\n", PLV_NAME, client->id,
            client->level);
    return response;
}

int plv_unserialise(char **command, void **data)
{
    plv_target_t *target = 0;

    if (!strcmp(command[0], PLV_NAME) && get_argc(command) == 2 &&
        is_str_num(command[1])) {
        target = malloc(sizeof(plv_target_t));
        target->id = atoi(command[1]);
        *data = target;
        return 1;
    }
    return 0;
}

int plv_execute(void *data, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    plv_target_t *target = (plv_target_t *) data;

    (void) server;
    for (client_t *client = *cl->clients; client; client = client->next) {
        if (client->id == target->id) {
            client_send(pm, cl->client, PLV_ID, client);
            return 1;
        }
    }
    return 0;
}
