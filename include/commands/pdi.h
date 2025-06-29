#ifndef PDI_H_
    #define PDI_H_

    #include "command.h"

    #define PDI_NAME "pdi"

struct pdi_s {
    int playerId;
};
typedef struct pdi_s pdi_t;

char *pdi_serialise(void *data);

#endif /* !PDI_H_ */
