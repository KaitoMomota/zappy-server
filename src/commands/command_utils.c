#include <string.h>
#include "command_list.h"

int unserialise_command(char **commandLine, void *data, server_t *server,
    client_t *client)
{
    if (!commandLine || !commandLine[0])
        return 0;
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (!strcmp(commandLine[0], commands[i].commandName) &&
            commands[i].unserialise && ((commands[i].commandType ==
            PLAYER_COMMAND && client != server->gui) ||
            (commands[i].commandType == ADMIN_COMMAND && client ==
            server->gui)))
            return commands[i].unserialise(commandLine, data);
    }
    return COULD_NOT_FIND_COMMAND;
}

int get_command_index_by_id(int id)
{
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (commands[i].packetId == id)
            return i;
    }
    return -1;
}
