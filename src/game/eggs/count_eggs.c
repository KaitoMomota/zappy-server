#include "team.h"

int count_eggs(egg_t *egg)
{
    int i = 0;

    for (; egg; egg = egg->next)
        i++;
    return i;
}
