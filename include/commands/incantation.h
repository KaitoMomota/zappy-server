#ifndef INCANTATION_H_
    #define INCANTATION_H_

    #include "command.h"

    #define INCANTATION_NAME "Incantation"
    #define ELEVATION_UNDER_WAY "Elevation underway"
    #define CURRENT_LEVEL "Current level"
    #define INCANTATION_TIME 0
    #define INCANTATION_PROCESS_TIME 300

struct incantation_players_s {
    int socketId;
    int id;
    struct incantation_players_s *next;
};
typedef struct incantation_players_s incantation_players_t;

struct incantation_command_s {
    int evolutionIndex;
    int xLocation;
    int yLocation;
    incantation_players_t *players;
};
typedef struct incantation_command_s incantation_command_t;

int elevation_under_way_serialise(void *, int toWriteIn);
int incantation_serialise(void *, int toWriteIn);
int incantation_unserialise(char **, void **);
static int get_player_count(client_t *where, client_t **clients);
int incantation_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);
void make_incantation(poll_manager_t *pm, server_t *server,
    client_t **clients, incantation_command_t *command);
client_t *get_anyone_still_alive(incantation_command_t *command,
    client_t **clients);
void cancel_incantation(incantation_command_t *command, client_t **clients,
    poll_manager_t *pm);

#endif /* !INCANTATION_H_ */
