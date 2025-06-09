#include <unistd.h>
#include "client.h"
#include "poll_manager.h"

static void swap_polls(poll_manager_t *poll, int fIndex, int sIndex)
{
    struct pollfd tmp = poll->polls[fIndex];

    poll->polls[fIndex] = poll->polls[sIndex];
    poll->polls[sIndex] = tmp;
}

// Magic Tricks :O
static int poll_remove_by_index(poll_manager_t *poll, int index, int socketId)
{
    swap_polls(poll, index, poll->pollSize - 1);
    poll->pollSize--;
    close(socketId);
    return 1;
}

int poll_remove_client(poll_manager_t *poll, client_t *client)
{
    if (poll->pollSize == 0)
        return 0;
    if (poll->pollSize == 1) {
        poll->pollSize--;
        return 1;
    }
    for (int i = 0; i < poll->pollSize; i++) {
        if (poll->polls[i].fd == client->socketId)
            return poll_remove_by_index(poll, i, client->socketId);
    }
    return 0;
}
