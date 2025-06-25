#ifndef SST_H_
    #define SST_H_

    #include "command.h"

    #define SST_NAME "sst"

struct sst_s {
    int frequence;
};
typedef struct sst_s sst_t;

int sst_serialise(void *, int toWriteIn);
int sst_unserialise(char **, void **);
int sst_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !SST_H_ */
