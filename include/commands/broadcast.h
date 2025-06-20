#ifndef BROADCAST_H_
    #define BROADCAST_H_

    #include "client.h"
    #include "command.h"

    #define BROADCAST_TIME 7
    #define BROADCAST_NAME "Broadcast"

int broadcast_serialise(void *, int toWriteIn);
int broadcast_unserialise(char **, void **);
int broadcast_execute(void *, poll_manager_t *, server_t *, client_target_t *);

struct broadcast_s {
    char *message;
    int direction;
};
typedef struct broadcast_s broadcast_t;

#endif /* !BROADCAST_H_ */
