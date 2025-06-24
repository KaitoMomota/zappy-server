#ifndef PIN_H_
    #define PIN_H_

    #include "commands/ppo.h"
    #include "command.h"

    #define PIN_NAME "pin"

typedef struct ppo_target_s pin_target_t;

int pin_serialise(void *, int toWriteIn);
int pin_unserialise(char **, void **);
int pin_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !PIN_H_ */
