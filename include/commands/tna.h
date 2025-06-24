#ifndef TNA_H_
    #define TNA_H_

    #include "command.h"

    #define TNA_NAME "tna"

int tna_serialise(void *, int toWriteIn);
int tna_unserialise(char **, void **);
int tna_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);


#endif /* !TNA_H_ */
