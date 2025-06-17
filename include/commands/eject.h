#ifndef EJECT_H_
    #define EJECT_H_

    #include "command.h"

    #define EJECT_NAME "Eject"
    #define EJECT_INFO "eject"
    #define EJECT_TIME 7

struct push_event_s {
    client_t *victim;
    enum Direction dir;
};
typedef struct push_event_s push_event_t;

int eject_serialise(void *, int toWriteIn);
int eject_unserialise(char **, void **);
int eject_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);


#endif /* !EJECT_H_ */
