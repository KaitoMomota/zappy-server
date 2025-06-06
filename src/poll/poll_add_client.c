#include "poll_manager.h"
#include "client.h"

int poll_add_client(poll_manager_t *poll, client_t *client, short flags)
{
    if (!client || !client->socketId == 0)
        return 0;
    return poll_insert(poll, client->socketId, flags);
}
