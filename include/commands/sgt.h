#ifndef SGT_H_
    #define SGT_H_

    #include "command.h"

    #define SGT_NAME "sgt"

int sgt_serialise(void *, int toWriteIn);
int sgt_unserialise(char **, void **);
int sgt_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !SGT_H_ */
