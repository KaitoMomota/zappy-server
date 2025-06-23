#ifndef INCANTATION_STRUCT_H_
    #define INCANTATION_STRUCT_H_

    #include "item.h"

struct incantation_s {
    int items[ITEM_COUNT - 1];
    int nbPlayers;
};
typedef struct incantation_s incantation_t;

#endif /* !INCANTATION_STRUCT_H_ */
