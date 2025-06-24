#include "poll_manager.h"

int gui_send(poll_manager_t *pm, server_t *server, int packetId, void *data)
{
    if (!server->gui)
        return 0;
    return client_send(pm, server->gui, packetId, data);
}

// IT DOES NOT FREE U IDIOT :)
int client_send(poll_manager_t *pollManager, client_t *client, int packetId,
    void *data)
{
    command_queue_t *toSend = 0;

    if (!client)
        return 0;
    toSend = init_queue_command(packetId, data);
    if (!toSend)
        return 0;
    if (!client->commandQueue) {
        client->commandQueue = toSend;
        poll_edit_client_flags(pollManager, client, POLLIN | POLLOUT);
        return 1;
    }
    toSend->next = client->commandQueue;
    client->commandQueue->prev = toSend;
    client->commandQueue = toSend;
    poll_edit_client_flags(pollManager, client, POLLIN | POLLOUT);
    return 1;
}
