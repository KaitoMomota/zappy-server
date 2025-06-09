#ifndef CLIENT_H_
    #define CLIENT_H_

    #define LIVE_TIME 126
    #define GUI_NAME "GRAPHIC"

// TODO: Add team
// TODO: Add position
// TODO: Add direction
// TODO: add level
// TODO: add inventory
struct client_s {
    char *buffer;
    struct client_s *next;
    struct client_s *prev;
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

#endif /* !CLIENT_H_ */
