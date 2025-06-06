#include "poll_manager.h"

static int poll_edit_flags_by_index(poll_manager_t *poll,
    int index, short newFlags)
{
    poll->polls[index].events = newFlags;
    return 1;
}

int poll_edit_client_flags(poll_manager_t *poll, client_t *client,
    short newFlags)
{
    for (int i = 0; i < poll->pollSize; i++) {
        if (poll->polls[i].fd == client->socketId)
            return poll_edit_flags_by_index(poll, i, newFlags);
    }
    return 0;
}
