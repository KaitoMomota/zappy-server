#ifndef FORK_H_
    #define FORK_H_

    #include "command.h"

    #define FORK_NAME "Fork"
    #define FORK_TIME 42

int fork_serialise(void *, int toWriteIn);
int fork_unserialise(char **, void **);
int fork_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !FORK_H_ */
