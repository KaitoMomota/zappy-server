#ifndef COMMAND_LIST_H_
    #define COMMAND_LIST_H_

    #include "command.h"
    #include "commands/forward.h"
    #include "commands/welcome.h"
    #include "commands/login_details.h"

    #define COMMAND_SIZE 3

static const command_t commands[COMMAND_SIZE + 1] = {
    {FORWARD_NAME, &forward_serialise, &forward_unserialise, &forward_execute,
        PLAYER_COMMAND, FORWARD_ID},
    {WELCOME_NAME, &welcome_serialise, &welcome_unserialise, 0,
        PLAYER_COMMAND, WELCOME_ID},
    {LOGIN_NAME, &login_serialise, &login_unserialise, 0,
        PLAYER_COMMAND, LOGIN_ID},
    {0}
};


#endif /* !COMMAND_LIST_H_ */
