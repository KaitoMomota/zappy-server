#ifndef TAKE_H_
    #define TAKE_H_

    #include "command.h"

    #define TAKE_TIME 7
    #define TAKE_NAME "Take"

int take_serialise(void *, int toWriteIn);
int take_unserialise(char **, void **);
int take_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !TAKE_H_ */
