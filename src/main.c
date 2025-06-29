#include "event_queue.h"
#include "utilitary.h"
#include "zappy_arguments.h"
#include "command.h"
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
    server->frequence = parser->frequences;
    create_map(&server->map, parser->width, parser->height);
    init_teams(server, parser->teams, parser->authorizedClients);
    return 1;
}

static void add_server_events(server_t *server)
{
    int spawnEvent = time_unit_to_ms(20, server->frequence);
    event_data_t data = {.data = 0, .eventType = ETERNAL};

    printf("Spawn Event: %d\n", spawnEvent);
    add_event_to_queue(server->serverEvents, (int[2]) {spawnEvent, 0},
        &spawn_items, &data);
    spawn_items(0, 0, server, 0);
}

static int destroy_server(server_t *server, poll_manager_t *pm,
    client_t **clients, event_queue_manager_t **queueManager)
{
    (void) queueManager;
    (void) clients;
    if (server->winningTeam) {
        gui_send(pm, server, SEG_ID, server->winningTeam);
        printf("The winning team is: %s, GG WP :D ! :3 >\\<\n",
            server->winningTeam->teamName);
    }
    return 0;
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
    while (!server.winningTeam)
        poll_loop(&pollManager, &server, &clients, &queueManager);
    return destroy_server(&server, &pollManager, &clients, &queueManager);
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
