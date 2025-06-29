#ifndef EDI_H_
    #define EDI_H_

    #include "command.h"

    #define EDI_NAME "edi"

struct edi_s {
    int eggId;
};
typedef struct edi_s edi_t;

char *edi_serialise(void *);

#endif /* !EDI_H_ */
