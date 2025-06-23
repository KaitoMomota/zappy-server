#ifndef INCANTATION_LIST_H_
    #define INCANTATION_LIST_H_

    #include "incantation_struct.h"

    #define INCANTATION_COUNT 7

static const incantation_t incantations[INCANTATION_COUNT] = {
    {{1, 0, 0, 0, 0, 0}, 1},
    {{1, 1, 1, 0, 0, 0}, 2},
    {{2, 0, 1, 0, 2, 0}, 2},
    {{1, 1, 2, 0, 1, 0}, 4},
    {{1, 2, 1, 3, 0, 0}, 4},
    {{1, 2, 3, 0, 1, 0}, 6},
    {{2, 2, 2, 2, 2, 1}, 6}
};


#endif /* !INCANTATION_LIST_H_ */
