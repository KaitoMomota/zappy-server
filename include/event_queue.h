#ifndef EVENT_H_
    #define EVENT_H_

    #include "poll_manager.h"

enum EventType {
    ONE_TIME_THING, MAY_HAPPEN_A_FEW_TIME, ETERNAL
};

enum EventQueueType {
    ONE_BY_ONE, ALL
};

struct event_data_s {
    void *data;
    enum EventType eventType;
};
typedef struct event_data_s event_data_t;

struct event_s {
    int executedTimes;
    enum EventType eventType;
    void (*eventMethod)(event_data_t *, poll_manager_t *, server_t *,
        client_target_t *);
    int executeIn;
    struct event_s *next;
    struct event_s *prev;
};
typedef struct event_s event_t;

struct event_queue_s {
    event_t *event;
    enum EventQueueType queueType;
};
typedef struct event_queue_s event_queue_t;

// Data[1] =< How many times (if event type is MAY_HAPPEN_A_FEW_TIME)
int add_event_to_queue(event_queue_t *queue, int data[2], void (*eventMethod)
    (event_data_t *, poll_manager_t *, server_t *, client_target_t *),
    enum EventType type);
event_queue_t *create_event_queue(enum EventQueueType type);
void remove_event_from_queue(event_queue_t *list, event_t *queue);

#endif /* !EVENT_H_ */
