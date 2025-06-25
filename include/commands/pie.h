#ifndef PIE_H_
    #define PIE_H_

    #include "command.h"
    #include "commands/incantation.h"

    #define PIE_NAME "pie"

struct pie_s {
    int xPosition;
    int yPosition;
    int result;
};
typedef struct pie_s pie_t;

int pie_serialise(void *, int toWriteIn);

#endif /* !PIE_H_ */
