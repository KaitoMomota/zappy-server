#include "zappy_options.h"
#include <stdio.h>

static int parse_teams(zappy_args_t *parser, char **args, int *i)
{
    if ((*args && !(*args + 1)) || is_option(*args + 1))
        return 0;
    parser->firstTeam = (*args + 1);
    args++;
    while (*args && !is_option(*args))
        args++;
    parser->lastTeam = *args ? *args : parser->firstTeam;
    return 1;
}

int check_options_values(zappy_args_t *parser, char **args, int argc)
{
    int count = 1;
    int result = 0;

    while (count < argc) {
        if (!is_option(args[count])) {
            parser->what = UNKNOWN_OPTION;
            parser->where = args[count];
            return 0;
        }
        result = options[get_option_index(args[count])].optionParser(parser, args + count + 1);
        if (result == 0) {
            parser->what = WRONG_VALUE;
            parser->where = options[get_option_index(args[count])].optionName;
            return 0;
        }
        count += result;
        count++;
    }
    return 1;
}
