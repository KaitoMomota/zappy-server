#ifndef PBC_H_
    #define PBC_H_

    #include "command.h"

    #define PBC_NAME "pbc"

struct pbc_s {
    client_t *emitter;
    char *message;
};
typedef struct pbc_s pbc_t;

int pbc_serialise(void *, int toWriteIn);

#endif /* !PBC_H_ */
