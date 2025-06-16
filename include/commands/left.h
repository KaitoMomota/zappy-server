#ifndef LEFT_H_
    #define LEFT_H_

    #include "command.h"

    #define LEFT_TIME 7
    #define LEFT_NAME "Left"

int left_serialise(void *, int toWriteIn);
int left_unserialise(char **, void **);
int left_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !LEFT_H_ */
