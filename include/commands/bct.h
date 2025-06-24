#ifndef BCT_H_
    #define BCT_H_

    #include "command.h"

    #define BCT_NAME "bct"

struct bct_response_s {
    tile_t *tile;
    int xPosition;
    int yPosition;
};
typedef struct bct_response_s bct_response_t;

struct bct_s {
    int xPosition;
    int yPosition;
};
typedef struct bct_s bct_t;

int bct_serialise(void *, int toWriteIn);
int bct_unserialise(char **, void **);
int bct_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !BCT_H_ */
