#include "utilitary.h"
#include "command.h"
#include "event_queue.h"
#include "poll_manager.h"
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

static int poll_execute_client_commands(poll_manager_t *pollManager,
    server_t *server, client_target_t *clientTarget,
    char readBuffer[BUFFER_SIZE])
{
    int rsp = 0;
    char **commands = str_split(readBuffer, TERMINATOR_STR);

    if (clientTarget->client->eventQueue->isBlocked)
        return 1;
    if (!strcmp(readBuffer, "\n"))
        return execute_command(pollManager, server, clientTarget, "");
    for (int i = 0; commands[i] && i < MAX_COMMAND; i++) {
        if (!commands[i + 1] && !is_last_char(readBuffer, TERMINATOR_CHAR)) {
            add_buffer(clientTarget->client, commands[i]);
            continue;
        }
        if (!execute_command(pollManager, server, clientTarget, commands[i]))
            return 0;
    }
    return 1;
}

static int poll_send_client_commands(poll_manager_t *pollManager,
    server_t *server, client_target_t *clientTarget)
{
    client_t *client = clientTarget->client;

    write_commands(pollManager, server, clientTarget);
    if (!clientTarget->client->commandQueue)
        poll_edit_client_flags(pollManager, client, POLLIN);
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
        if (!poll_execute_client_commands(pollManager,
            server, &trgt, readBuffer))
                rsp = client_send(pollManager, trgt.client, KO_ID, 0);
    }
    if (clientEvent->event & POLLOUT)
        poll_send_client_commands(pollManager, server, &trgt);
    return rsp;
}
