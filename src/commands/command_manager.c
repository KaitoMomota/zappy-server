#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "event_queue.h"
#include "commands/login_details.h"
#include "utilitary.h"
#include "command_list.h"
#include "client.h"
#include "server.h"
#include "command.h"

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

static void send_eggs(poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    enw_t *enw = 0;

    for (team_t **teams = server->teams; *teams; teams++) {
        for (egg_t *egg = (*teams)->eggs; egg; egg = egg->next) {
            enw = malloc(sizeof(enw_t));
            enw->playerId = -1;
            enw->egg = egg;
            gui_send(pm, server, ENW_ID, enw);
        }
    }
}

static void send_players(poll_manager_t *pm, server_t *server,
    client_target_t *target)
{
    pin_target_t *pinTarget = 0;

    for (client_t *cl = *target->clients; cl; cl = cl->next) {
        if (cl->egg && cl->team) {
            pinTarget = malloc(sizeof(pin_target_t));
            pinTarget->id = cl->id;
            gui_send(pm, server, PNW_ID, cl);
            gui_send(pm, server, PIN_ID, pinTarget);
            gui_send(pm, server, PLV_ID, pinTarget);
        }
    }
}

static int try_execute_gui(poll_manager_t *pollManager, server_t *server,
    client_target_t *target, char *command)
{
    enw_t *enw = 0;

    if (strcmp(command, GUI_NAME) || server->gui)
        return BAD_PARAMETERS;
    server->gui = target->client;
    printf("%s\n", "[*] Could authentify as GUI !");
    gui_send(pollManager, server, MSZ_ID, server);
    gui_send(pollManager, server, SGT_ID, server);
    gui_send(pollManager, server, MCT_ID, server);
    mct_execute(0, pollManager, server, target);
    tna_execute(0, pollManager, server, target);
    send_eggs(pollManager, server, target);
    send_players(pollManager, server, target);
    return EXECUTED;
}

static void inform_gui_connection(poll_manager_t *pm, server_t *server,
    client_t *client)
{
    gui_send(pm, server, PNW_ID, client);
    gui_send(pm, server, EBO_ID, client->egg);
}

static int execute_team(poll_manager_t *pollManager, server_t *server,
    client_target_t *target, char *command)
{
    login_info_t *loginInfo = create_login_info(server);

    printf("[*] Tried to authenticate with %s..\n", command);
    for (team_t **teams = server->teams; *teams; teams++) {
        if (!strcmp((*teams)->teamName, command) &&
            (*teams)->remainingConnections > 0 &&
            affiliate_egg_to_client(*teams, target->client)) {
            printf("%s\n", "[*] Could authentify !");
            target->client->team = *teams;
            (*teams)->remainingConnections--;
            loginInfo->clientNum = (*teams)->remainingConnections;
            target->client->id = server->totalConnections;
            server->totalConnections++;
            target->client->egg->socketId = target->client->id;
            client_send(pollManager, target->client, LOGIN_ID, loginInfo);
            inform_gui_connection(pollManager, server, target->client);
            return EXECUTED;
        }
    }
    return try_execute_gui(pollManager, server, target, command);
}

static void inform_fork_gui(server_t *server, poll_manager_t *pm,
    client_target_t *target)
{
    gui_send(pm, server, PFK_ID, target->client);
}

int create_execute_command_event(server_poll_manager_t *serverPollManager,
    client_target_t *target, void *data, int commandIndex)
{
    poll_manager_t *pm = serverPollManager->pm;
    server_t *server = serverPollManager->server;
    int datas[2] = {0, 0};
    client_command_t *clientCommand = 0;
    event_data_t eventData = {0};

    datas[0] = time_unit_to_ms(commands[commandIndex].executeTime,
        server->frequence);
    clientCommand = malloc(sizeof(client_command_t));
    clientCommand->client = target->client;
    clientCommand->commandIndex = commandIndex;
    clientCommand->data = data;
    eventData = (event_data_t) {.data = clientCommand,
        .eventType = ONE_TIME_THING};
    add_event_to_queue(target->client->eventQueue, datas,
        &execute_command_handler, &eventData);
    if (commands[commandIndex].packetId == FORK_ID)
        inform_fork_gui(server, pm, target);
    return 1;
}

int execute_command(poll_manager_t *pm, server_t *server,
    client_target_t *target, char *command)
{
    char *executeCommand = target->client->buffer ?
        strjoin(target->client->buffer, command) : command;
    char **commandLine = 0;
    void *data = 0;
    int result = 0;
    server_poll_manager_t serverPm = {.pm = pm, .server = server};

    target->client->buffer = 0;
    commandLine = str_split(executeCommand, " \t");
    if (!target->client->egg && target->client != server->gui)
        return execute_team(pm, server, target, command);
    printf("[!] Executing command: %s\n", executeCommand);
    result = unserialise_command(commandLine, &data, server, target->client);
    if (result != EXECUTED)
        return result;
    for (int i = 0; i < COMMAND_SIZE; i++)
        if (!strcmp(commandLine[0], commands[i].commandName))
            return create_execute_command_event(&serverPm, target, data, i);
    return 0;
}

int write_commands(poll_manager_t *pollManager, server_t *server,
    client_target_t *target)
{
    client_t *client = target->client;
    command_queue_t *toDelete = 0;
    command_queue_t *toSend = get_tail(client->commandQueue);
    int index = 0;

    while (toSend) {
        index = get_command_index_by_id(toSend->packetId);
        if (index == -1) {
            fprintf(stderr, "Could not find packet [%d] to send, skipping..\n",
                toSend->packetId);
            continue;
        }
        if (commands[index].serialise(toSend->data, client->socketId) == -1)
            break;
        toDelete = toSend;
        toSend = toSend->prev;
        remove_command_from_queue(client, toDelete);
    }
    return 1;
}
