#include "command_list.h"
#include "event_queue.h"

void execute_command_handler(event_data_t *data, poll_manager_t *pm,
    server_t *server, client_t **clients)
{
    client_command_t *clientCommand = (client_command_t *) data->data;
    client_target_t target = {.client = clientCommand->client,
        .clients = clients};

    if (!commands[clientCommand->commandIndex].execute(clientCommand->data, pm,
        server, &target))
        client_send(pm, target.client, KO_ID, 0);
}
