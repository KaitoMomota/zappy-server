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
    int executed;
    event_data_t data;
    void (*eventMethod)(event_data_t *, poll_manager_t *, server_t *,
        client_t **);
    int executeInCpy;
    int executeIn;
    struct event_s *next;
    struct event_s *prev;
};
typedef struct event_s event_t;

struct event_queue_manager_s {
    event_queue_t *eventQueue;
    struct event_queue_manager_s *next;
    struct event_queue_manager_s *prev;
};
typedef struct event_queue_manager_s event_queue_manager_t;

struct event_queue_s {
    event_t *event;
    enum EventQueueType queueType;
    int isBlocked;
};
typedef struct event_queue_s event_queue_t;

int add_event_to_queue(event_queue_t *queue, int data[2], void (*eventMethod)
    (event_data_t *, poll_manager_t *, server_t *, client_t **),
    event_data_t *eventData);
event_queue_t *create_event_queue(event_queue_manager_t **manager,
    enum EventQueueType type);
event_queue_t *create_event_queue_with_server(server_t *server,
    enum EventQueueType type);
void remove_event_from_queue(event_queue_t *list, event_t *queue);
event_t *get_closest_event(event_queue_manager_t *eventManager);
void event_remove_time(event_queue_manager_t *eventManager, int time);
void events_execute(event_queue_manager_t *eventManager,
    server_t *server, client_t **clients, poll_manager_t *pm);
void lock_event_queue(event_queue_t *queue);
void unlock_event_queue(event_queue_t *queue);

/* Server Events */
void spawn_items(event_data_t *data, poll_manager_t *pm, server_t *server,
    client_t **clients);

/* Client Events */
void execute_command_handler(event_data_t *data, poll_manager_t *pm,
    server_t *server, client_t **clients);
void loose_hp(event_data_t *data, poll_manager_t *pm, server_t *server,
    client_t **clients);
void kill_player(poll_manager_t *pm, client_t *client);

#endif /* !EVENT_H_ */
