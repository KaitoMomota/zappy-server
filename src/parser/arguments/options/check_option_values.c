#include "zappy_options.h"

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
        result = options[get_option_index(args[count])].optionParser(
            parser, args + count + 1);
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
