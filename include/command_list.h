#ifndef COMMAND_LIST_H_
    #define COMMAND_LIST_H_

    #include "command.h"
    #include "commands/forward.h"
    #include "commands/welcome.h"
    #include "commands/login_details.h"
    #include "commands/ok.h"
    #include "commands/ko.h"

    #define COMMAND_SIZE 5

static const command_t commands[COMMAND_SIZE + 1] = {
    {FORWARD_NAME, &forward_serialise, &forward_unserialise, &forward_execute,
        PLAYER_COMMAND, FORWARD_ID, 7},
    {WELCOME_NAME, &welcome_serialise, 0, 0,
        PLAYER_COMMAND, WELCOME_ID, 0},
    {LOGIN_NAME, &login_serialise, 0, 0,
        PLAYER_COMMAND, LOGIN_ID, 0},
    {OK_NAME, &ok_serialise, 0, 0,
        PLAYER_COMMAND, OK_ID, 0},
    {KO_NAME, &ko_serialise, 0, 0,
        PLAYER_COMMAND, KO_ID, 0},
    {0}
};

#endif /* !COMMAND_LIST_H_ */
