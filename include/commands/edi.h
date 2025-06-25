#ifndef EDI_H_
    #define EDI_H_

    #include "command.h"

    #define EDI_NAME "edi"

struct edi_s {
    int eggId;
};
typedef struct edi_s edi_t;

int edi_serialise(void *, int toWriteIn);

#endif /* !EDI_H_ */
