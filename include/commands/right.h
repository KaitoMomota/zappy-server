#ifndef RIGHT_H_
    #define RIGHT_H_

    #include "command.h"

    #define RIGHT_TIME 7
    #define RIGHT_NAME "Right"

int right_serialise(void *, int toWriteIn);
int right_unserialise(char **, void **);
int right_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !RIGHT_H_ */
