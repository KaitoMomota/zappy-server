#ifndef UTILITARY_H_
    #define UTILITARY_H_

    #include "client.h"

    #define MAX(a, b) ((a) > (b) ? (a) : (b))
    #define ABS(x) ((x) < 0 ? -(x) : (x))

int time_unit_to_ms(int timeUnit, int frequence);
int is_str_num(char *str);
char **str_split(char *str, char *delims);
int str_has_character(char *str, char c);
char *strjoin(char *dest, char *src);
int is_last_char(char *str, char c);
int get_argc(char **argv);
int count_digits(int number);
command_queue_t *get_tail(command_queue_t *queue);

#endif /* !UTILITARY_H_ */
