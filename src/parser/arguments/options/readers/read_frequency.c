#include <stdlib.h>
#include <utilitary.h>
#include "zappy_arguments.h"

int read_frequency(zappy_args_t *parser, char **args)
{
    if (!args || !*args || !is_str_num(*args))
        return 0;
    parser->frequences = atoi(*args);
    return 1;
}
