#include "event_queue.h"
#include "incantation_list.h"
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
    incantation_command_t *command)
{
    for (int i = 0; i < ITEM_COUNT - 1; i++) {
        remove_item_at_tile(map, get_tile_at(map,
            command->xLocation, command->yLocation), i,
            incantations[i].items[i]);
    }
}

void make_incantation(poll_manager_t *pm, server_t *server,
    client_t **clients, incantation_command_t *command)
{
    client_t *concernedClient = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
            concernedClient = get_client_by_fd(*clients, player->socketId);
            if (concernedClient && concernedClient->egg &&
                concernedClient->egg->xPosition == command->xLocation &&
                    concernedClient->egg->yPosition == command->yLocation) {
                client_send(pm, concernedClient, INCANTATION_ID,
                    concernedClient);
                concernedClient->level++;
            }
            if (concernedClient && concernedClient->egg &&
                ((concernedClient->egg->yPosition != command->yLocation) ||
                (concernedClient->egg->xPosition != command->xLocation)))
                client_send(pm, concernedClient, KO_ID, 0);
            if (concernedClient)
                unlock_event_queue(concernedClient->eventQueue);
    }
    remove_incantation_items(&server->map, command);
}
