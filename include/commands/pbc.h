#ifndef PBC_H_
    #define PBC_H_

    #include "command.h"

    #define PBC_NAME "pbc"

struct pbc_s {
    client_t *emitter;
    char *message;
};
typedef struct pbc_s pbc_t;

char *pbc_serialise(void *data);

#endif /* !PBC_H_ */
