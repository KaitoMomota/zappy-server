#include "command_list.h"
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
    int commandIndex = get_command_index_by_id(packetId);

    if (!client)
        return 0;
    put_inside_buffer(&client->sendBuffer,
        commands[commandIndex].serialise(data));
    poll_edit_client_flags(pollManager, client, POLLIN | POLLOUT);
    return 1;
}
