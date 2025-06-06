#ifndef ZAPPY_OPTIONS_H_
    #define ZAPPY_OPTIONS_H_

    #include "zappy_arguments.h"

struct option_s {
    char *optionFlag;
    char *optionName;
    int optionIndex;
    int (*optionParser)(zappy_args_t *, char **);
};
typedef struct option_s option_t;

static const struct option_s options[OPTION_NUMBER + 1] = {
    {"-p", "[-p] server port", 0, &read_port},
    {"-x", "[-x] map width", 1, &read_width},
    {"-y", "[-y] map height", 2, &read_height},
    {"-n", "[-n] number of teams", 3, &read_teams},
    {"-c", "[-c] authorized clients per team", 4, &read_authorized_clients},
    {"-f", "[-f] frequency (time unit used for actions)", 5, &read_frequency},
    {0}
};

#endif /* !ZAPPY_OPTIONS_H_ */
