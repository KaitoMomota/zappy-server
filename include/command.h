#ifndef COMMAND_H_
    #define COMMAND_H_

    #include "poll_manager.h"

    #define MAX_COMMAND 10
    #define TERMINATOR_STR "\n"
    #define TERMINATOR_CHAR '\n'

struct command_s {
    char *commandName;
    char *(*serialise)(void *);
    int (*unserialise)(char **, void *);
    int (*execute)(void *, poll_manager_t *, server_t *, client_target_t *);
};
typedef struct command_s command_t;

int execute_command(poll_manager_t *pollManager, server_t *server,
    client_target_t *target, char *command);
int unserialise_command(char **commandLine, void *data);

#endif /* !COMMAND_H_ */
