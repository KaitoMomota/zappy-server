#ifndef SST_H_
    #define SST_H_

    #include "command.h"

    #define SST_NAME "sst"

struct sst_s {
    int frequence;
};
typedef struct sst_s sst_t;

char *sst_serialise(void *data);
int sst_unserialise(char **, void **);
int sst_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !SST_H_ */
