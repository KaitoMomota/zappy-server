#include <stdlib.h>
#include "event_queue.h"

// Data[0] => In how much time it will be executed
// Data[1] =< How many times (if event type is MAY_HAPPEN_A_FEW_TIME)
int add_event_to_queue(event_queue_t *queue, int data[2], void (*eventMethod)
    (event_data_t *, poll_manager_t *, server_t *, client_target_t *),
    enum EventType type)
{
    int inHowMuchTime = data[0];
    int howManyTimes = data[1];
    event_queue_t *newNode = 0;
    event_t *event = malloc(sizeof(event_t));

    event->eventMethod = eventMethod;
    event->eventType = type;
    event->executedTimes = event->eventType == MAY_HAPPEN_A_FEW_TIME ?
        howManyTimes : 0;
    event->executeIn = inHowMuchTime;
    event->next = 0;
    event->prev = 0;
    if (!queue->event) {
        queue->event = event;
        return 1;
    }
    event->next = queue->event;
    queue->event->prev = event;
    queue->event = event;
    return 1;
}
