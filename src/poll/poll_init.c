#include <sys/poll.h>
#include <stdlib.h>
#include "poll_manager.h"

int poll_init(poll_manager_t *poll)
{
    poll->pollSize = 0;
    poll->pollMaxSize = POLL_FIRST_SIZE;
    poll->polls = calloc(poll->pollMaxSize, sizeof(struct pollfd));
    return 1;
}
