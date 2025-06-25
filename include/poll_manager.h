#ifndef POLL_H_
    #define POLL_H_

    #include "client.h"
    #include "server.h"

    #include <poll.h>
    #include <stdint.h>
    #include <stddef.h>
    #include <sys/types.h>

    #define POLL_FIRST_SIZE 80

struct poll_manager_s {
    struct pollfd *polls;
    int pollSize;
    int pollMaxSize;
};
typedef struct poll_manager_s poll_manager_t;

struct server_poll_manager_s {
    server_t *server;
    poll_manager_t *pm;
};
typedef struct server_poll_manager_s server_poll_manager_t;

struct server_manager_s {
    event_queue_manager_t *eventQueue;
    poll_manager_t *pollManager;
};
typedef struct server_manager_s server_manager_t;

int poll_add_client(poll_manager_t *poll, client_t *client, short flags);
int poll_add_server(poll_manager_t *poll, server_t *server);
int poll_init(poll_manager_t *poll);
int poll_insert(poll_manager_t *poll, int socket, short flags);
int poll_loop(poll_manager_t *pollManager, server_t *server,
    client_t **clients, event_queue_manager_t **queueManager);
int poll_remove_client(poll_manager_t *poll, client_t *client);
int poll_edit_client_flags(poll_manager_t *poll, client_t *client,
    short newFlags);

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags);
client_t *server_add_client_with_packets(poll_manager_t *poll,
    client_t **clients, int datas[2], command_queue_t *commands);

client_t *poll_server(poll_manager_t *poll, server_t *server,
    client_t **clients);
int poll_client(poll_manager_t *pollManager, server_t *server,
    client_t **clients, client_event_t *clientEvent);

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags);
int server_remove_client(server_t *server, poll_manager_t *poll,
    client_t **clients, int socketId);
int client_send(poll_manager_t *pollManager, client_t *client, int packetId,
    void *data);
int gui_send(poll_manager_t *pm, server_t *server, int packetId, void *data);
void delete_non_affiliated_eggs_at(server_t *server, team_t *team,
    int positions[2], poll_manager_t *pm);


#endif /* !POLL_H_ */
