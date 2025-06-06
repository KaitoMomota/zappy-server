#include <string.h>
#include "zappy_options.h"

int get_option_index(char *arg)
{
    for (int i = 0; i < OPTION_NUMBER; i++) {
        if (!strcmp(options[i].optionFlag, arg))
            return options[i].optionIndex;
    }
    return -1;
}
