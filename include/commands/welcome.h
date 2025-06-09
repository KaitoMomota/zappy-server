#ifndef WELCOME_H_
    #define WELCOME_H_

    #include "command.h"

    #define WELCOME_NAME "WELCOME"

int welcome_serialise(void *, int toWriteIn);
int welcome_unserialise(char **, void *);
int welcome_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !WELCOME_H_ */
