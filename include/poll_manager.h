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

int poll_add_client(poll_manager_t *poll, client_t *client, short flags);
int poll_add_server(poll_manager_t *poll, server_t *server);
int poll_init(poll_manager_t *poll);
int poll_insert(poll_manager_t *poll, int socket, short flags);
int poll_loop(poll_manager_t *pollManager, server_t *server,
    client_t **clients);
int poll_remove_client(poll_manager_t *poll, client_t *client);
int poll_edit_client_flags(poll_manager_t *poll, client_t *client,
    short newFlags);

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags);
int server_add_client_with_packets(poll_manager_t *poll, client_t **clients,
    int datas[2], command_queue_t *commands);

int poll_server(poll_manager_t *poll, server_t *server, client_t **clients);
int poll_client(poll_manager_t *pollManager, server_t *server,
    client_t **clients, client_event_t *clientEvent);

int server_add_client(poll_manager_t *poll, client_t **clients, int socketId,
    short flags);
int server_remove_client(poll_manager_t *poll, client_t **clients,
    int socketId);
int client_send(poll_manager_t *pollManager, client_t *client, int packetId,
    void *data);

#endif /* !POLL_H_ */
