#ifndef CLIENT_H_
    #define CLIENT_H_

// TODO: Add team
struct client_s {
    int socketId;
    struct client_s *next;
    struct client_s *prev;
};
typedef struct client_s client_t;

#endif /* !CLIENT_H_ */
