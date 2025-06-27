#ifndef BROADCAST_H_
    #define BROADCAST_H_

    #include "client.h"
    #include "command.h"

    #define BROADCAST_TIME 7
    #define BROADCAST_NAME "Broadcast"

    #define SURROUNDING_TILE_COUNT 8

struct broadcast_help_s {
    int tilesId[SURROUNDING_TILE_COUNT];
};
typedef struct broadcast_help_s broadcast_help_t;

static const broadcast_help_t broadcastHelper[] = {
    {{1, 2, 3, 4, 5, 6, 7, 8}},
    {{3, 4, 5, 6, 7, 8, 1, 2}},
    {{5, 6, 7, 8, 1, 2, 3, 4}},
    {{7, 8, 1, 2, 3, 4, 5, 6}}
};

int broadcast_serialise(void *, int toWriteIn);
int broadcast_unserialise(char **, void **);
int broadcast_execute(void *, poll_manager_t *, server_t *, client_target_t *);

struct broadcast_s {
    char *message;
    int direction;
};
typedef struct broadcast_s broadcast_t;

#endif /* !BROADCAST_H_ */
