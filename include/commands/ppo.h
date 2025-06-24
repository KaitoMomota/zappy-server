#ifndef PPO_H_
    #define PPO_H_

    #include "command.h"

    #define PPO_NAME "ppo"

struct ppo_target_s {
    int ppoId;
};
typedef struct ppo_target_s ppo_target_t;

int ppo_serialise(void *, int toWriteIn);
int ppo_unserialise(char **, void **);
int ppo_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !PPO_H_ */
