#include <string.h>
#include <stdio.h>
#include "zappy_options.h"

// Should not throw a -1 if used properly ;)
static int get_index_first_missing_option(int optionsPresence[OPTION_NUMBER])
{
    for (int i = 0; i < OPTION_NUMBER; i++) {
        if (!optionsPresence[i])
            return i;
    }
    return -1;
}

static int has_all_options(int optionsPresence[OPTION_NUMBER])
{
    for (int i = 0; i < OPTION_NUMBER; i++) {
        if (!optionsPresence[i])
            return 0;
    }
    return 1;
}

int check_options(zappy_args_t *parser, char **args, int argc)
{
    int optionsPresence[OPTION_NUMBER] = {0};
    int optionIndex = 0;

    for (int i = 1; i < argc; i++) {
        if (!is_option(args[i]))
            continue;
        optionIndex = get_option_index(args[i]);
        if (optionsPresence[optionIndex] == 1) {
            parser->what = REDEFINED_OPTION;
            parser->where = options[optionIndex].optionName;
            return 0;
        }
        optionsPresence[optionIndex] = 1;
    }
    if (!has_all_options(optionsPresence)) {
        parser->what = MISSING_OPTION;
        parser->where =
            options[get_index_first_missing_option(optionsPresence)].optionName;
        return 0;
    }
    return 1;
}
