#ifndef COMMAND_H_
    #define COMMAND_H_

    #include "poll_manager.h"

    #define MAX_COMMAND 10
    #define TERMINATOR_STR "\n"
    #define TERMINATOR_CHAR '\n'

    #define FORWARD_ID 0
    #define WELCOME_ID 1
    #define LOGIN_ID 2
    #define OK_ID 3
    #define KO_ID 4
    #define RIGHT_ID 5
    #define LEFT_ID 6
    #define CONNECT_NBR_ID 7
    #define TAKE_ID 8
    #define SET_ID 9
    #define FORK_ID 10
    #define EJECT_ID 11
    #define PUSH_ID 12
    #define INVENTORY_ID 13
    #define LOOK_ID 14
    #define BROADCAST_ID 15
    #define INCANTATION_ID 16
    #define ELEVATION_UNDER_WAY_ID 17
    #define MSZ_ID 18
    #define BCT_ID 19
    #define MCT_ID 20
    #define TNA_ID 21
    #define PNW_ID 22
    #define PPO_ID 23
    #define PLV_ID 24
    #define PIN_ID 25
    #define PEX_ID 26
    #define PBC_ID 27
    #define PIC_ID 28
    #define PIE_ID 29
    #define PFK_ID 30
    #define PDR_ID 31
    #define PGT_ID 32
    #define PDI_ID 33
    #define ENW_ID 34
    #define EBO_ID 35
    #define EDI_ID 36
    #define SGT_ID 37
    #define SST_ID 38
    #define SEG_ID 39
    #define SMG_ID 40
    #define SUC_ID 41
    #define SBP_ID 42

enum CommandType {
    ADMIN_COMMAND, PLAYER_COMMAND
};

struct command_s {
    char *commandName;
    int (*serialise)(void *, int);
    int (*unserialise)(char **, void **);
    int (*execute)(void *, poll_manager_t *, server_t *, client_target_t *);
    enum CommandType commandType;
    int packetId;
    int executeTime;
};
typedef struct command_s command_t;

struct client_command_s {
    client_t *client;
    int commandIndex;
    void *data;
};
typedef struct client_command_s client_command_t;

int execute_command(poll_manager_t *pollManager, server_t *server,
    client_target_t *target, char *command);
int unserialise_command(char **commandLine, void *data, server_t *server,
    client_t *client);
int get_command_index_by_id(int id);
int write_commands(poll_manager_t *pollManager, server_t *server,
    client_target_t *target);

#endif /* !COMMAND_H_ */
