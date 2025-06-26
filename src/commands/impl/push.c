#include "commands/push.h"
#include "commands/eject.h"
#include <stdio.h>

static int convert_to_k(direction_t dir)
{
    switch (dir) {
        case UPWARDS:
            return 3;
        case RIGHTWARDS:
            return 1;
        case LEFTWARDS:
            return 5;
        case BACKWARDS:
            return 7;
    }
    return -1;
}

int push_serialise(void *pushData, int toWriteIn)
{
    push_event_t *pushEvent = (push_event_t *) pushData;

    return dprintf(toWriteIn, "%s: %d\n", EJECT_INFO,
        convert_to_k(pushEvent->dir));
}
