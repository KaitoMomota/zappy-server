#include <stdlib.h>
#include <utilitary.h>
#include "zappy_arguments.h"

int read_height(zappy_args_t *parser, char **args)
{
    if (!args || !*args || !is_str_num(*args))
        return 0;
    parser->height = atoi(*args);
    return 1;
}
