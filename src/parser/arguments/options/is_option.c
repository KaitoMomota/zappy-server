#include <string.h>
#include "zappy_options.h"

int is_option(char *arg)
{
    for (int i = 0; i < OPTION_NUMBER; i++) {
        if (!strcmp(options[i].optionFlag, arg))
            return 1;
    }
    return 0;
}
