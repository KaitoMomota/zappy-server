#ifndef COMMAND_LIST_H_
    #define COMMAND_LIST_H_

    #include "command.h"
    #include "commands/forward.h"

    #define COMMAND_SIZE 1

    #define FORWARD_ID 0

static const command_t commands[COMMAND_SIZE + 1] = {
    {FORWARD_NAME, &forward_serialise, &forward_unserialise, &forward_execute,
        PLAYER_COMMAND, FORWARD_ID},
    {0}
};


#endif /* !COMMAND_LIST_H_ */
