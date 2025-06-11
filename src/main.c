#include "event_queue.h"
#include "utilitary.h"
#include "zappy_arguments.h"
#include "server.h"
#include "poll_manager.h"
#include "client.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <unistd.h>

static int assign_zappy_parser_to_server(zappy_args_t *parser,
    server_t *server)
{
    server->port = parser->port;
    server->map.height = parser->height;
    server->map.width = parser->width;
    server->frequence = parser->frequences;
    init_teams(server, parser->teams, parser->authorizedClients);
}

static void yay(event_data_t *data, poll_manager_t *pm, server_t *server,
    client_t **clients)
{
    printf("Spawning Items :O\n");
}

static void add_server_events(server_t *server)
{
    int spawnEvent = (int)((20.0 / server->frequence) * 1000);
    event_data_t *data = malloc(sizeof(event_data_t));

    printf("Spawn Event: %d\n", spawnEvent);
    data->data = 0;
    data->eventType = ETERNAL;
    add_event_to_queue(server->serverEvents, (int[2]) {spawnEvent, 0}, &yay,
        data);
}

static int run_server(zappy_args_t *parser)
{
    server_t server;
    client_t *clients = 0;
    poll_manager_t pollManager;
    event_queue_manager_t *queueManager = 0;

    init_server(&server);
    assign_zappy_parser_to_server(parser, &server);
    open_server(&server);
    if (!server.isOpen) {
        fprintf(stderr, "%s at %d, %s..\n",
            COULD_NOT_OPEN_SERVER, server.port, ABORTING_STR);
        return 84;
    }
    poll_init(&pollManager);
    poll_add_server(&pollManager, &server);
    queueManager = server.eventManager;
    add_server_events(&server);
    while (1)
        poll_loop(&pollManager, &server, &clients, &queueManager);
    return 0;
}

int main(int argc, char **argv)
{
    zappy_args_t parser;

    init_zappy_arg_parser(&parser);
    check_options(&parser, argv, argc);
    check_options_values(&parser, argv, argc);
    print_zappy_error(&parser);
    return parser.what == NO_ERROR ? run_server(&parser) : 84;
}
