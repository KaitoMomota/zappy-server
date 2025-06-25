#ifndef PGT_H_
    #define PGT_H_

    #include "command.h"
    #include "commands/pdr.h"

    #define PGT_NAME "pgt"

typedef struct pdr_s pgt_t;

int pgt_serialise(void *, int toWriteIn);

#endif /* !PGT_H_ */
