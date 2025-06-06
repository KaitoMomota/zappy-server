#ifndef ZAPPY_ARGUMENTS_H_
    #define ZAPPY_ARGUMENTS_H_

    #define OPTION_NUMBER 6

    #define NO_OPTION "No option '"
    #define WAS_DECLARED "' was declared."

    #define OPTION "Option '"
    #define WAS_REDEFINED "' has already been defined."

    #define HAS_WRONG_VALUE "' has wrong value."

    #define SHOULD_BE_VALID_NUM "Should be a valid positive non-null number."
    #define NO_TEAMS "You should atleast include the name of a single team."

    #define VALUE_OF "Value of '"
    #define IS_UNDEFINED "' is undefined."

enum zappy_status {
    NO_ERROR, MISSING_OPTION, INVALID_WIDTH, INVALID_HEIGHT,
    INVALID_CLIENT, INVALID_FREQUENCY, TOO_MUCH_OPTIONS, UNKNOWN_OPTION,
    REDEFINED_OPTION, WRONG_VALUE
};

struct zappy_args_s {
    int port;
    int width;
    int height;
    char **teams;
    int authorizedClients;
    int frequences;
    char *where;
    enum zappy_status what;
};
typedef struct zappy_args_s zappy_args_t;

int is_option(char *option);
int get_option_index(char *arg);

int check_options(zappy_args_t *parser, char **args, int argc);
void init_zappy_arg_parser(zappy_args_t *parser);
void print_zappy_error(zappy_args_t *args);

int check_options_values(zappy_args_t *parser, char **args, int argc);

int read_port(zappy_args_t *parser, char **args);
int read_width(zappy_args_t *parser, char **args);
int read_height(zappy_args_t *parser, char **args);
int read_teams(zappy_args_t *parser, char **args);
int read_authorized_clients(zappy_args_t *parser, char **args);
int read_frequency(zappy_args_t *parser, char **args);

#endif /* !ZAPPY_ARGUMENTS_H_ */
