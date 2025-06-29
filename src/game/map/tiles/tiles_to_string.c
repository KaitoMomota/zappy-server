#include <stdlib.h>
#include <string.h>
#include "map.h"
#include "commands/look.h"

int calculate_tiles_string_length(tile_t **tiles, int size, client_t *clients,
    look_tile_t *data)
{
    int totalLength = 0;

    for (int i = 0; i < size; i++) {
        if (i != 0)
            totalLength += 2;
        totalLength += calculate_tile_string_length(tiles[i], clients,
            data[i].xPosition, data[i].yPosition);
    }
    return totalLength;
}

char *tiles_to_string(tile_t **tiles, int size, client_t *clients,
    look_tile_t *data)
{
    int total = calculate_tiles_string_length(tiles, size, clients, data);
    char *tilesString = 0;
    char *createdString = 0;
    int index = 1;

    tilesString = calloc(total + 4, sizeof(char));
    tilesString[0] = '[';
    for (int i = 0; i < size; i++) {
        if (i != 0) {
            memcpy(tilesString + index, ", ", sizeof(char) * 2);
            index += 2;
        }
        createdString = tile_to_string(tiles[i], clients,
            data[i].xPosition, data[i].yPosition);
        memcpy(tilesString + index, createdString, strlen(createdString));
        index += strlen(createdString);
        free(createdString);
    }
    memcpy(tilesString + index, "]\n", sizeof(char) * 2);
    return tilesString;
}
