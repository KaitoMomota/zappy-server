#ifndef SET_H_
    #define SET_H_

    #include "command.h"

    #define SET_NAME "Set"
    #define SET_TIME 7

int set_serialise(void *, int toWriteIn);
int set_unserialise(char **, void **);
int set_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !SET_H_ */
