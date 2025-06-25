#ifndef SERVER_H_
    #define SERVER_H_

    #include "team.h"
    #include "map.h"

    #define COULD_NOT_OPEN_SERVER "Could not open server"
    #define ABORTING_STR "aborting"

    #define BUFFER_SIZE 8192

typedef struct event_queue_s event_queue_t;
typedef struct event_queue_manager_s event_queue_manager_t;
typedef client_t gui_t;

struct server_s {
    int socketId;
    int port;
    int frequence;
    int isOpen;
    int totalConnections;
    map_t map;
    team_t **teams;
    event_queue_manager_t *eventManager;
    gui_t *gui;
    event_queue_t *serverEvents;
};
typedef struct server_s server_t;

void init_server(server_t *server);
int open_server(server_t *server);

void init_teams(server_t *teams, char **teamsName, int connectionNumber);
void create_eggs(team_t *team, map_t *map, int howMuch);
egg_t *create_egg(team_t *team, map_t *map);
void init_egg(egg_t *egg, map_t *map);
int delete_egg(server_t *server, egg_t *egg);

int count_eggs(egg_t *egg);

int has_non_affiliated_egg_at(team_t *team, int xPosition, int yPosition);
void delete_non_affiliated_eggs_at(server_t *server, team_t *team,
    int xPosition, int yPosition);

#endif /* !SERVER_H_ */
