#include "commands/incantation.h"
#include "utilitary.h"
#include "commands/pic.h"
#include <stdio.h>
#include <stdlib.h>

static int count_client_list_size(incantation_command_t *command)
{
    int size = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
        if (size != 0)
            size++;
        size += count_digits(player->id) + 1;
    }
    return size;
}

static char *create_client_list(incantation_command_t *command)
{
    char *clientList =
        calloc(count_client_list_size(command) + 1, sizeof(char));
    int size = 0;

    for (incantation_players_t *player = command->players; player;
        player = player->next) {
        if (size != 0) {
            clientList[size] = ' ';
            size++;
        }
        clientList[size] = '#';
        size++;
        sprintf(clientList + size, "%d", player->id);
        size += count_digits(player->id);
    }
    return clientList;
}

char *pic_serialise(void *data)
{
    incantation_command_t *command = (incantation_command_t *) data;
    char *createList = create_client_list(command);
    int size = snprintf(NULL, 0, "%s %d %d %d %s\n", PIC_NAME,
        command->xLocation, command->yLocation, command->evolutionIndex + 2,
        createList);
    char *response = calloc(size + 1, sizeof(char));

    snprintf(response, size + 1, "%s %d %d %d %s\n", PIC_NAME,
        command->xLocation, command->yLocation, command->evolutionIndex + 2,
        createList);
    return response;
}
