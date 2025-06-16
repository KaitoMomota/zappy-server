#include "commands/push.h"
#include "commands/eject.h"
#include <stdio.h>

int push_serialise(void *pushData, int toWriteIn)
{
    push_event_t *pushEvent = (push_event_t *) pushData;

    return dprintf(toWriteIn, "%s\n", PUSH_NAME);
}
