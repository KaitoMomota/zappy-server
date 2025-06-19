#include <stdlib.h>
#include <string.h>
#include "item_definition.h"
#include "map.h"

static void put_space_if(char *str, int *index, int condition)
{
    if (condition) {
        str[*index] = ' ';
        *index = *index + 1;
    }
}

static int get_player_count(client_t *client, int x, int y)
{
    int count = 0;

    for (; client; client = client->next) {
        if (client->egg && client->egg->xPosition == x &&
            client->egg->yPosition == y)
            count++;
    }
    return count;
}

int calculate_tile_string_length(tile_t *tile, client_t *client, int x,
    int y)
{
    int length = 0;
    int playerCount = get_player_count(client, x, y);
    const char *itemName = 0;

    length += playerCount != 0 ? 6 * playerCount + playerCount - 1 : 0;
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (tile->items[i] == 0)
            continue;
        if (length != 0)
            length++;
        itemName = get_item_name(i);
        length += strlen(itemName) * tile->items[i] +
            tile->items[i] - 1;
    }
    return length;
}

static void put_players(char *tileString, int playerCount, int *index)
{
    for (int i = 0; i < playerCount; i++) {
        put_space_if(tileString, index, i);
        memcpy(tileString + *index, "player", strlen("player"));
        *index = *index + 6;
    }
}

char *tile_to_string(tile_t *tile, client_t *clients, int x, int y)
{
    int totalLength = calculate_tile_string_length(tile, clients, x, y);
    int index = 0;
    char *tileString = calloc(totalLength + 1, sizeof(char));
    const char *itemName = 0;
    int playerCount = get_player_count(clients, x, y);

    put_players(tileString, playerCount, &index);
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (tile->items[i] == 0)
            continue;
        put_space_if(tileString, &index, index);
        for (int times = 0; times < tile->items[i]; times++) {
            put_space_if(tileString, &index, times);
            itemName = get_item_name(i);
            memcpy(tileString + index, itemName,
                strlen(itemName) * sizeof(char));
            index += strlen(itemName);
        }
    }
    return tileString;
}
