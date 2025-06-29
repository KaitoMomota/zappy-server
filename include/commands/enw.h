#ifndef ENW_H_
    #define ENW_H_

    #include "command.h"

    #define ENW_NAME "enw"

struct enw_s {
    int playerId;
    egg_t *egg;
};
typedef struct enw_s enw_t;

char *enw_serialise(void *);

#endif /* !ENW_H_ */
