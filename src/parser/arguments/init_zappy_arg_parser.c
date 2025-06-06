#include "zappy_arguments.h"

void init_zappy_arg_parser(zappy_args_t *parser)
{
    parser->authorizedClients = -1;
    parser->firstTeam = 0;
    parser->lastTeam = 0;
    parser->frequences = -1;
    parser->height = -1;
    parser->width = -1;
    parser->what = 0;
    parser->port = -1;
}
