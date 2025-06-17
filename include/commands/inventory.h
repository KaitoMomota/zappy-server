#ifndef INVENTORY_H_
    #define INVENTORY_H_

    #include "command.h"

    #define INVENTORY_TIME 1
    #define INVENTORY_NAME "Inventory"

int inventory_serialise(void *, int toWriteIn);
int inventory_unserialise(char **, void **);
int inventory_execute(void *, poll_manager_t *, server_t *, client_target_t *);

#endif /* !INVENTORY_H_ */
