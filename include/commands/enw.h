#ifndef ENW_H_
    #define ENW_H_

    #include "command.h"

    #define ENW_NAME "enw"

struct enw_s {
    int playerId;
    egg_t *egg;
};
typedef struct enw_s enw_t;

int enw_serialise(void *, int toWriteIn);

#endif /* !ENW_H_ */
