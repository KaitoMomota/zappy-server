#include "poll_manager.h"
#include "command.h"
#include "incantation_list.h"
#include "event_queue.h"
#include "utilitary.h"
#include "commands/incantation.h"
#include "commands/pie.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int incantation_serialise(void *data, int toWriteIn)
{
    client_t *client = (client_t *) data;

    return dprintf(toWriteIn, "%s: %d\n", CURRENT_LEVEL, client->level);
}

int incantation_unserialise(char **commandLine, void **)
{
    return !strcmp(commandLine[0], INCANTATION_NAME);
}

static int has_enough_players(client_t *where, client_t **clients)
{
    int xPosition = where->egg->xPosition;
    int yPosition = where->egg->yPosition;
    int level = where->level;
    int count = 0;

    for (client_t *client = *clients; client; client = client->next) {
        if (client->egg && client->egg->xPosition == xPosition &&
            client->egg->yPosition == yPosition &&
            client->level == level)
            count++;
    }
    if (where->level == 7) {
        printf("[X] This is how many i found on that incantation: :O %d\n", count);
    }
    return count >= incantations[level - 1].nbPlayers;
}

static void freeze_all_players_in_case(client_t *where, client_t **clients)
{
    int xPosition = where->egg->xPosition;
    int yPosition = where->egg->yPosition;
    int level = where->level;

    for (client_t *client = *clients; client; client = client->next) {
        if (client->egg && client->egg->xPosition == xPosition &&
            client->egg->yPosition == yPosition && client->level == level)
            lock_event_queue(client->eventQueue);
    }
}

static int has_enough_material(server_t *server, client_t *client)
{
    tile_t *tile = get_tile_at(&server->map, client->egg->xPosition,
        client->egg->yPosition);
    int incantationIndex = client->level - 1;

    for (int i = 0; i < ITEM_COUNT - 1; i++) {
        if (get_item_count_at_tile(tile, i) < incantations[incantationIndex]
            .items[i])
            return 0;
    }
    return 1;
}

static void add_client_to_incantation(incantation_command_t *command,
    int socketId, int id)
{
    incantation_players_t *player = 0;

    if (!command)
        return;
    player = malloc(sizeof(incantation_players_t));
    player->socketId = socketId;
    player->id = id;
    player->next = 0;
    if (!command->players) {
        command->players = player;
        return;
    }
    player->next = command->players;
    command->players = player;
}

static incantation_command_t *create_incantation_data(client_t *chief,
    client_t **clients, poll_manager_t *pm)
{
    incantation_command_t *command = malloc(sizeof(incantation_command_t));
    int xPosition = chief->egg->xPosition;
    int yPosition = chief->egg->yPosition;
    int level = chief->level;

    for (client_t *client = *clients; client; client = client->next) {
        if (client->egg && client->egg->xPosition == xPosition &&
            client->egg->yPosition == yPosition && client->level == level)
            lock_event_queue(client->eventQueue);
    }
    command->evolutionIndex = level - 1;
    command->players = 0;
    for (client_t *client = *clients; client; client = client->next) {
        if (client->egg && client->egg->xPosition == xPosition &&
            client->egg->yPosition == yPosition && client->level == level) {
            add_client_to_incantation(command, client->socketId, client->id);
            client_send(pm, client, ELEVATION_UNDER_WAY_ID, 0);
        }
    }
    return command;
}

static int calculate_alive_players_at(incantation_command_t *command,
    client_t **clients)
{
    int count = 0;
    client_t *client = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
            if (!is_still_connected(clients, player->socketId))
                continue;
            client = get_client_by_fd(*clients, player->socketId);
            if (client && client->egg &&
                client->egg->xPosition == command->xLocation &&
                client->egg->yPosition == command->yLocation)
                count++;
    }
    return count;
}

void perform_incantation(event_data_t *data, poll_manager_t *pm,
    server_t *server, client_t **clients)
{
    incantation_command_t *command = (incantation_command_t *) data->data;
    int alivePlayers = calculate_alive_players_at(command, clients);
    int evolutionLevel = command->evolutionIndex;
    client_t *client = get_anyone_still_alive(command, clients);
    pie_t *pie = malloc(sizeof(pie_t));

    pie->xPosition = command->xLocation;
    pie->yPosition = command->yLocation;
    pie->result = 1;
    if (client && alivePlayers >= incantations[evolutionLevel].nbPlayers &&
        has_enough_material(server, client)) {
        make_incantation(pm, server, clients, command);
    } else {
        pie->result = 0;
        cancel_incantation(command, clients, pm);
    }
    gui_send(pm, server, PIE_ID, pie);
}

int incantation_execute(void *, poll_manager_t *pm, server_t *server,
    client_target_t *cl)
{
    incantation_command_t *command = 0;
    event_data_t data;

    if (cl->client->level == 7) {
        printf("%s\n", "[X] LEVEL 7: Trying incantation..");
    }
    if (!has_enough_material(server, cl->client) ||
        !has_enough_players(cl->client, cl->clients) ||
        cl->client->level == 8)
        return 0;
    freeze_all_players_in_case(cl->client, cl->clients);
    command = create_incantation_data(cl->client, cl->clients, pm);
    command->xLocation = cl->client->egg->xPosition;
    command->yLocation = cl->client->egg->yPosition;
    data = (event_data_t) {.data = command,
        .eventType = ONE_TIME_THING};
    gui_send(pm, server, PIC_ID, command);
    add_event_to_queue(server->serverEvents, (int[2]) {
        time_unit_to_ms(INCANTATION_PROCESS_TIME, server->frequence), 0},
        &perform_incantation, &data);
    return 1;
}
