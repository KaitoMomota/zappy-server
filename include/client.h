#ifndef CLIENT_H_
    #define CLIENT_H_

// TODO: Add team
struct client_s {
    int socketId;
    struct client_s *next;
    struct client_s *prev;
};
typedef struct client_s client_t;

int get_client_count(client_t *client);
int add_client(client_t **clients, client_t *client);
void init_client(client_t *client, int socketId);
client_t *create_client(int socketId);
int remove_client_by_fd(client_t **clients, int fd);
int remove_client(client_t **clients, client_t *client);

#endif /* !CLIENT_H_ */
