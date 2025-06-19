#ifndef LOOK_H_
    #define LOOK_H_

    #include "command.h"
    #include "map.h"

    #define LOOK_TIME 7
    #define LOOK_NAME "Look"

struct look_tile_s {
    int xPosition;
    int yPosition;
};
typedef struct look_tile_s look_tile_t;

struct look_response_s {
    map_t *map;
    client_t *clients;
    look_tile_t *tiles;
};
typedef struct look_response_s look_response_t;

int look_serialise(void *, int toWriteIn);
int look_unserialise(char **, void **);
int look_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !LOOK_H_ */
