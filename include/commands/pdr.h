#ifndef PDR_H_
    #define PDR_H_

    #include "command.h"

    #define PDR_NAME "pdr"

struct pdr_s {
    client_t *client;
    item_type_t item;
};
typedef struct pdr_s pdr_t;

int pdr_serialise(void *, int toWriteIn);

#endif /* !PDR_H_ */
