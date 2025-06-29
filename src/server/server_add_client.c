#include <stdio.h>
#include "poll_manager.h"
#include "server.h"
#include "client.h"

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags)
{
    client_t *client = create_client(socketId);

    if (!add_client(clients, client))
        return 0;
    return poll_add_client(poll, client, flags);
}

client_t *server_add_client_with_packet(poll_manager_t *poll,
    client_t **clients, int datas[2], int packetId)
{
    int socketId = datas[0];
    short flags = (short) datas[1];
    client_t *client = create_client(socketId);

    if (!add_client(clients, client))
        return 0;
    if (!poll_add_client(poll, client, flags))
        return 0;
    client_send(poll, client, packetId, 0);
    return client;
}
