#include "utilitary.h"
#include "command.h"
#include "event_queue.h"
#include "poll_manager.h"
#include "commands/login_details.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <unistd.h>

// TODO: Add a max to the buffer..
static void add_buffer(client_t *client, char *str)
{
    printf("[*] Adding to buffer: %s\n", str);
    printf("[*] Previous buffer: %s\n", client->buffer);
    if (!client->buffer)
        client->buffer = str;
    else
        client->buffer = strjoin(client->buffer, str);
    printf("[*] Current buffer: %s\n", client->buffer);
}

static int try_execute_command(poll_manager_t *pm, server_t *server,
    client_target_t *cl, char *command)
{
    return get_client_command_queue_size(cl->client) >= 10 ? 0 :
        execute_command(pm, server, cl, command);
}

static int poll_execute_client_commands(poll_manager_t *pollManager,
    server_t *server, client_target_t *clientTarget,
    char readBuffer[BUFFER_SIZE])
{
    int rsp = 1;
    char **commands = str_split(readBuffer, TERMINATOR_STR);

    if (clientTarget->client->eventQueue->isBlocked)
        return 1;
    if (!strcmp(readBuffer, "\n"))
        return execute_command(pollManager, server, clientTarget, "");
    for (int i = 0; commands[i]; i++) {
        if (!commands[i + 1] && !is_last_char(readBuffer, TERMINATOR_CHAR)) {
            add_buffer(clientTarget->client, commands[i]);
            continue;
        }
        rsp = try_execute_command(pollManager, server, clientTarget,
            commands[i]);
    }
    return rsp;
}

static int poll_send_client_commands(poll_manager_t *pollManager,
    server_t *server, client_target_t *clientTarget)
{
    client_t *client = clientTarget->client;

    write_commands(pollManager, server, clientTarget);
    if (!clientTarget->client->commandQueue)
        poll_edit_client_flags(pollManager, client, POLLIN);
}

static void send_appropriate_response(server_t *server, client_t *client,
    poll_manager_t *pm, int response)
{
    if (server->gui != client && response != EXECUTED) {
        client_send(pm, client, KO_ID, 0);
        return;
    }
    if (response == BAD_PARAMETERS)
        client_send(pm, client, SBP_ID, 0);
    if (response == COULD_NOT_FIND_COMMAND)
        client_send(pm, client, SUC_ID, 0);
}

int poll_client(poll_manager_t *pollManager, server_t *server,
    client_t **clients, client_event_t *clientEvent)
{
    char readBuffer[BUFFER_SIZE] = {0};
    size_t readedChars = 0;
    client_target_t trgt = {.client = clientEvent->client, .clients = clients};
    int rsp = 1;

    if (clientEvent->event & POLLIN) {
        readedChars = read(clientEvent->client->socketId, readBuffer,
            BUFFER_SIZE);
        if (readedChars == 0 || readedChars == -1)
            return 0;
        send_appropriate_response(server, clientEvent->client,
            pollManager, poll_execute_client_commands(pollManager,
            server, &trgt, readBuffer));
    }
    if (clientEvent->event & POLLOUT)
        poll_send_client_commands(pollManager, server, &trgt);
    return rsp;
}
