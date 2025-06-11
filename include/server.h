#ifndef SERVER_H_
    #define SERVER_H_

    #include "team.h"

    #define COULD_NOT_OPEN_SERVER "Could not open server"
    #define ABORTING_STR "aborting"

    #define BUFFER_SIZE 8192

typedef struct event_queue_s event_queue_t;
typedef struct event_queue_manager_s event_queue_manager_t;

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
    team_t **teams;
    event_queue_manager_t *eventManager;
    event_queue_t *serverEvents;
};
typedef struct server_s server_t;

void init_server(server_t *server);
int open_server(server_t *server);

void init_teams(server_t *teams, char **teamsName, int connectionNumber);


#endif /* !SERVER_H_ */
