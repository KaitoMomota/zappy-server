#ifndef CLIENT_H_
    #define CLIENT_H_

    #include "team.h"

    #define LIVE_TIME 126
    #define GUI_NAME "GRAPHIC"

struct command_queue_s {
    int packetId;
    void *data;
    struct command_queue_s *next;
    struct command_queue_s *prev;
};
typedef struct command_queue_s command_queue_t;

typedef struct event_queue_s event_queue_t;

// TODO: Add team
// TODO: Add position
// TODO: Add direction
// TODO: add level
// TODO: add inventory
struct client_s {
    char *buffer;
    struct client_s *next;
    struct client_s *prev;
    command_queue_t *commandQueue;
    team_t *team;
    event_queue_t *eventQueue;
    egg_t *egg;
    int socketId;
};
typedef struct client_s client_t;

struct client_target_s {
    client_t **clients;
    client_t *client;
};
typedef struct client_target_s client_target_t;

struct client_event_s {
    client_t *client;
    short event;
};
typedef struct client_event_s client_event_t;

int get_client_count(client_t *client);
int add_client(client_t **clients, client_t *client);
void init_client(client_t *client, int socketId);
client_t *create_client(int socketId);
int remove_client_by_fd(client_t **clients, int fd);
int remove_client(client_t **clients, client_t *client);
client_t *get_client_by_fd(client_t *clients, int socketId);
int remove_command_from_queue(client_t *client, command_queue_t *command);
void clear_client_events(client_t *client);

command_queue_t *init_queue_command(int packetId, void *data);

int affiliate_egg_to_client(team_t *team, client_t *client);

#endif /* !CLIENT_H_ */
