#ifndef TEAM_H_
    #define TEAM_H_

    #include "direction.h"

typedef struct client_s client_t;

struct egg_s {
    int socketId;
    int xPosition;
    int yPosition;
    int eggId;
    enum Direction direction;
    struct egg_s *next;
    struct egg_s *prev;
};
typedef struct egg_s egg_t;

struct team_s {
    char *teamName;
    int remainingConnections;
    int levelMax;
    egg_t *eggs;
};
typedef struct team_s team_t;

#endif /* !TEAM_H_ */
