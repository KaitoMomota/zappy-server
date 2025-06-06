#include <stdio.h>
#include <string.h>
#include "zappy_arguments.h"

static void print_missing_option(zappy_args_t *args)
{
    fprintf(stderr, "[!] %s%s%s\n", NO_OPTION, args->where, WAS_DECLARED);
}

static void print_redefined_option(zappy_args_t *args)
{
    fprintf(stderr, "[!] %s%s%s\n", OPTION, args->where, WAS_REDEFINED);
}

static void print_wrong_value(zappy_args_t *args)
{
    fprintf(stderr, "[!] %s%s%s\n", OPTION, args->where, HAS_WRONG_VALUE);
    fprintf(stderr, "%s\n", strstr(args->where, "-n") ? NO_TEAMS :
        SHOULD_BE_VALID_NUM);
}

static void print_unknown_option(zappy_args_t *args)
{
    fprintf(stderr, "[!] %s%s%s\n", VALUE_OF, args->where, IS_UNDEFINED);
}

static void print_zappy_args(zappy_args_t *args)
{
    printf("Port: %d\n", args->port);
    printf("Width: %d\n", args->width);
    printf("Height: %d\n", args->height);
    printf("Frequence: %d\n", args->frequences);
    printf("Authorized Client: %d\n", args->authorizedClients);
    for (char **teams = args->teams; *teams; teams++)
        printf("%s\n", *teams);
}

void print_zappy_error(zappy_args_t *args)
{
    switch (args->what) {
        case MISSING_OPTION:
            print_missing_option(args);
            break;
        case REDEFINED_OPTION:
            print_redefined_option(args);
            break;
        case WRONG_VALUE:
            print_wrong_value(args);
            break;
        case UNKNOWN_OPTION:
            print_unknown_option(args);
            break;
        default:
            print_zappy_args(args);
            break;
    }
}
