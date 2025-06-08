#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include "server.h"

int open_server(server_t *server)
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    int optVal = 1;
    struct sockaddr_in params;

    memset(&params, 0, sizeof(params));
    params.sin_family = AF_INET;
    params.sin_addr.s_addr = INADDR_ANY;
    params.sin_port = htons(server->port);
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &optVal,
        sizeof(optVal));
    if (bind(serverSocket, (struct sockaddr *) &params,
        sizeof(struct sockaddr_in)) == -1)
        return 0;
    if (listen(serverSocket, SOMAXCONN) == -1)
        return 0;
    server->isOpen = 1;
    server->socketId = serverSocket;
    return server->isOpen;
}
