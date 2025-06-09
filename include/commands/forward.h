#ifndef FORWARD_H_
    #define FORWARD_H_

    #include "command.h"
    #include <stdio.h>

    #define FORWARD_TIME 7
    #define FORWARD_NAME "Forward"

int forward_serialise(void *, int toWriteIn);
int forward_unserialise(char **, void *);
int forward_execute(void *, poll_manager_t *, server_t *, client_target_t *);


#endif /* !FORWARD_H_ */
