#include <string.h>
#include <stdlib.h>
#include "utilitary.h"
#include "command_list.h"

int unserialise_command(char **commandLine, void *data)
{
    if (!commandLine || !commandLine[0])
        return 0;
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (!strcmp(commandLine[0], commands[i].commandName))
            return commands[i].unserialise(commandLine, data);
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
        printf("[!] Could not unserialise %s :/\n", executeCommand);
        return 1;
    }
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (!strcmp(commandLine[0], commands[i].commandName))
            return commands[i].execute(data, pollManager, server, target);
    }
    return 0;
}

int write_commands(poll_manager_t *pollManager, server_t *server,
    client_target_t *target)
{
    client_t *client = target->client;
    int index = 0;

    for (command_queue_t *toSend = client->commandQueue; toSend;
        toSend = toSend->next) {
        index = get_command_index_by_id(toSend->packetId);
        if (index == -1) {
            fprintf(stderr, "Could not find packet [%d] to send, skipping..",
                toSend->packetId);
            continue;
        }
        if (commands[index].serialise(toSend->data, client->socketId) == -1)
            break;
        if (remove_command_from_queue(client, toSend))
            free(toSend);
    }
    return 1;
}

int get_command_index_by_id(int id)
{
    for (int i = 0; i < COMMAND_SIZE; i++) {
        if (commands[i].packetId == id)
            return i;
    }
    return -1;
}
