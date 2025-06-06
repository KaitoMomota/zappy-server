#include <zappy_arguments.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    zappy_args_t parser;

    init_zappy_arg_parser(&parser);
    check_options(&parser, argv, argc);
    check_options_values(&parser, argv, argc);
    print_zappy_error(&parser);
    return 0;
}
