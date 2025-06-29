#ifndef MSZ_H_
    #define MSZ_H_

    #include "command.h"

    #define MSZ_NAME "msz"

char *msz_serialise(void *data);
int msz_unserialise(char **, void **);
int msz_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !MSZ_H_ */
