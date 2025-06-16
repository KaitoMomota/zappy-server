#ifndef CONNECT_NBR_H_
    #define CONNECT_NBR_H_

    #include "command.h"

    #define CONNECT_NBR_NAME "Connect_nbr"

int connect_nbr_serialise(void *, int toWriteIn);
int connect_nbr_unserialise(char **, void **);
int connect_nbr_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !CONNECT_NBR_H_ */
