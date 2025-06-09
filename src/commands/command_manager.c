#include <string.h>
#include "utilitary.h"
#include "command_list.h"

int unserialise_command(char **commandLine, void *data)
{
    if (!commandLine || !commandLine[0])
        return 0;
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (!strcmp(commandLine[0], commands[i].commandName)) {
            return commands[i].unserialise(commandLine, data);
        }
    }
    return 0;
}

int execute_command(poll_manager_t *pollManager, server_t *server,
    client_target_t *target, char *command)
{
    char *executeCommand = target->client->buffer ?
        strjoin(target->client->buffer, command) : command;
    char **commandLine = 0;
    void *data = 0;

    target->client->buffer = 0;
    printf("[!] Executing command: %s\n", executeCommand);
    commandLine = str_split(executeCommand, " \t");
    if (!unserialise_command(commandLine, &data)) {
        printf("[!] Could not serialise %s :/\n", executeCommand);
        return 1;
    }
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (!strcmp(commandLine[0], commands[i].commandName))
            return commands[i].execute(data, pollManager, server, target);
    }
    return 0;
}
