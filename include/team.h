#ifndef TEAM_H_
    #define TEAM_H_

    #include "direction.h"

typedef struct client_s client_t;

struct egg_s {
    client_t *client;
    int xPosition;
    int yPosition;
    enum Direction direction;
    struct egg_s *next;
};
typedef struct egg_s egg_t;

struct team_s {
    char *teamName;
    int remainingConnections;
    egg_t *eggs;
};
typedef struct team_s team_t;

#endif /* !TEAM_H_ */
