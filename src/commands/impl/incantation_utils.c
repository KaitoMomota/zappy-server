#include <stdio.h>
#include "event_queue.h"
#include "incantation_list.h"
#include "commands/pie.h"
#include "commands/incantation.h"

client_t *get_anyone_still_alive(incantation_command_t *command,
    client_t **clients)
{
    client_t *client = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
            if (!is_still_connected(clients, player->socketId))
                continue;
            client = get_client_by_fd(*clients, player->socketId);
            if (client && client->egg &&
                client->egg->xPosition == command->xLocation &&
                client->egg->yPosition == command->yLocation)
                return client;
    }
    return 0;
}

static void remove_incantation_items(map_t *map,
    incantation_command_t *command, int incantationLevel)
{
    for (int i = 0; i < ITEM_COUNT - 1; i++) {
        remove_item_at_tile(map, get_tile_at(map,
            command->xLocation, command->yLocation), i,
            incantations[incantationLevel].items[i]);
    }
}

void cancel_incantation(incantation_command_t *command, client_t **clients,
    poll_manager_t *pm)
{
    client_t *unlock = 0;

    for (incantation_players_t *player = command->players; player;
    player = player->next) {
        unlock = get_client_by_fd(*clients, player->socketId);
        if (unlock) {
            unlock_event_queue(unlock->eventQueue);
            client_send(pm, unlock, KO_ID, 0);
        }
    }
}

static void end_game_check(server_t *server,
    incantation_command_t *command, client_t **clients)
{
    client_t *cl = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
            cl = get_client_by_fd(*clients, player->socketId);
            if (cl && cl->team && cl->level == 8)
                cl->team->levelMax++;
    }
    for (team_t **teams = server->teams; *teams; teams++) {
        if ((*teams)->levelMax == 6) {
            server->winningTeam = *teams;
            break;
        }
    }
}

void make_incantation(poll_manager_t *pm, server_t *server,
    client_t **clients, incantation_command_t *command)
{
    client_t *cl = 0;

    if (command->evolutionIndex == 6) {
        printf("%s\n", "[X] Y A UNE INCANTATION DE NIVEAU 7->8 BRO :O");
    }
    for (incantation_players_t *player = command->players; player;
        player = player->next) {
            cl = get_client_by_fd(*clients, player->socketId);
            if (cl && cl->egg && cl->egg->xPosition == command->xLocation &&
                    cl->egg->yPosition == command->yLocation) {
                client_send(pm, cl, INCANTATION_ID,
                    cl);
                gui_send(pm, server, PLV_ID, cl);
                cl->level++;
            }
            if (cl && cl->egg && ((cl->egg->yPosition != command->yLocation) ||
                (cl->egg->xPosition != command->xLocation)))
                client_send(pm, cl, KO_ID, 0);
            if (cl)
                unlock_event_queue(cl->eventQueue);
    }
    remove_incantation_items(&server->map, command, command->evolutionIndex);
    end_game_check(server, command, clients);
}
