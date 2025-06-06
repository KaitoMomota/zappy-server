#include <stdlib.h>
#include <utilitary.h>
#include "zappy_arguments.h"

int read_authorized_clients(zappy_args_t *parser, char **args)
{
    int readNumber = 0;

    if (!args || !*args || !is_str_num(*args))
        return 0;
    readNumber = atoi(*args);
    if (readNumber == 0)
        return 0;
    parser->authorizedClients = readNumber;
    return 1;
}
