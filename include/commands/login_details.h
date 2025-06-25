#ifndef LOGIN_DETAILS_H_
    #define LOGIN_DETAILS_H_

    #define LOGIN_NAME "LOGIN"
    #include "poll_manager.h"

    #define COULD_NOT_FIND_COMMAND -1
    #define BAD_PARAMETERS 0
    #define EXECUTED 1

struct login_info_s {
    int clientNum;
    int x;
    int y;
};
typedef struct login_info_s login_info_t;

login_info_t *create_login_info(server_t *server);

int login_serialise(void *, int toWriteIn);

#endif /* !LOGIN_DETAILS_H_ */
