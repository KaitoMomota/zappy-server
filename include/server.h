#ifndef SERVER_H_
    #define SERVER_H_

    #define COULD_NOT_OPEN_SERVER "Could not open server"
    #define ABORTING_STR "aborting"

    #define BUFFER_SIZE 8192

struct map_s {
    int width;
    int height;
};
typedef struct map_s map_t;

// TODO: Add map
struct server_s {
    int socketId;
    int port;
    int frequence;
    int isOpen;
    map_t map;
    char **teams;
};
typedef struct server_s server_t;

void init_server(server_t *server);
int open_server(server_t *server);


#endif /* !SERVER_H_ */
