#include <sys/socket.h>
#include "command.h"
#include "poll_manager.h"

client_t *poll_server(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    client_t *addedClient = 0;
    int otherSocket = accept(server->socketId, 0, 0);
    int datas[2] = {otherSocket, POLLIN | POLLOUT};
    command_queue_t *queue = init_queue_command(WELCOME_ID, 0);

    if (otherSocket < 0)
        return 0;
    addedClient =
        server_add_client_with_packets(pollManager, clients, datas, queue);
    return addedClient;
}
