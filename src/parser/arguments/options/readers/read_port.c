#include <stdlib.h>
#include <utilitary.h>
#include "zappy_arguments.h"
#include <stdio.h>

int read_port(zappy_args_t *parser, char **args)
{
    if (!args || !*args || !is_str_num(*args))
        return 0;
    parser->port = atoi(*args);
    return 1;
}
