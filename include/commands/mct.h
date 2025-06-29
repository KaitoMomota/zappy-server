#ifndef MCT_H_
    #define MCT_H_

    #include "command.h"
    #include "bct.h"

    #define MCT_NAME "mct"

char *mct_serialise(void *);
int mct_unserialise(char **, void **);
int mct_execute(void *, poll_manager_t *, server_t *,
    client_target_t *);

#endif /* !MCT_H_ */
