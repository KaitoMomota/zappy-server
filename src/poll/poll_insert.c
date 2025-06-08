#include <poll.h>
#include <stdlib.h>
#include "poll_manager.h"

static int poll_grow(poll_manager_t *poll)
{
    struct pollfd *tmp = 0;

    poll->pollMaxSize *= 2;
    tmp = realloc(poll->polls,
        poll->pollMaxSize * sizeof(struct pollfd));
    if (!tmp)
        return 0;
    poll->polls = tmp;
    return 1;
}

int poll_insert(poll_manager_t *poll, int socket, short flags)
{
    if (!poll || (poll->pollSize >= poll->pollMaxSize && !poll_grow(poll)))
        return 0;
    poll->polls[poll->pollSize] = (struct pollfd) {
        .fd = socket,
        .events = flags,
        .revents = 0
    };
    poll->pollSize++;
    return 1;
}
