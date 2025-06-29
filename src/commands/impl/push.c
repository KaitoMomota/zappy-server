#include "commands/push.h"
#include <stdlib.h>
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

char *push_serialise(void *pushData)
{
    push_event_t *pushEvent = (push_event_t *) pushData;
    int size = snprintf(NULL, 0, "%s: %d\n", EJECT_INFO,
        convert_to_k(pushEvent->dir));
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s: %d\n", EJECT_INFO,
            convert_to_k(pushEvent->dir));
    return response;
}
