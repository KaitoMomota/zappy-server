#ifndef SERVER_H_
    #define SERVER_H_

// TODO: Add map
struct server_s {
    int socketId;
    int port;
    int frequence;
    int isOpen;
};
typedef struct server_s server_t;

#endif /* !SERVER_H_ */
