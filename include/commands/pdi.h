#ifndef PDI_H_
    #define PDI_H_

    #include "command.h"

    #define PDI_NAME "pdi"

struct pdi_s {
    int playerId;
};
typedef struct pdi_s pdi_t;

int pdi_serialise(void *, int toWriteIn);

#endif /* !PDI_H_ */
