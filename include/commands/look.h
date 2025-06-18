#ifndef LOOK_H_
    #define LOOK_H_

    #include "command.h"

    #define LOOK_TIME 7
    #define LOOK_NAME "Look"

struct look_tile_s {
    int xPosition;
    int yPosition;
};
typedef struct look_tile_s look_tile_t;

int look_serialise(void *, int toWriteIn);
int look_unserialise(char **, void **);
int look_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !LOOK_H_ */
