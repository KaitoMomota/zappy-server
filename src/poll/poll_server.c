#include <sys/socket.h>
#include "command.h"
#include "poll_manager.h"

client_t *poll_server(poll_manager_t *pollManager, server_t *server,
    client_t **clients)
{
    client_t *addedClient = 0;
    int otherSocket = accept(server->socketId, 0, 0);
    int datas[2] = {otherSocket, POLLIN | POLLOUT};

    if (otherSocket < 0)
        return 0;
    addedClient =
        server_add_client_with_packet(pollManager, clients, datas, WELCOME_ID);
    return addedClient;
}
