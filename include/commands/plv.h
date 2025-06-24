#ifndef PLV_H_
    #define PLV_H_

    #include "commands/ppo.h"
    #include "command.h"

    #define PLV_NAME "plv"

typedef struct ppo_target_s plv_target_t;

int plv_serialise(void *, int toWriteIn);
int plv_unserialise(char **, void **);
int plv_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !PLV_H_ */
