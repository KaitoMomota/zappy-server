#include <string.h>
#include <stdlib.h>

int str_has_character(char *str, char c)
{
    return strchr(str, c) != 0;
}

char *strjoin(char *dest, char *src)
{
    int len = strlen(dest) + strlen(src);
    char *toAdd = malloc(sizeof(char) * (len + 1));
    int i = 0;

    for (i = 0; *dest; dest++) {
        toAdd[i] = *dest;
        i++;
    }
    for (; *src; src++) {
        toAdd[i] = *src;
        i++;
    }
    toAdd[i] = '\0';
    return toAdd;
}

int is_last_char(char *str, char c)
{
    if (!*str)
        return 0;
    return str[strlen(str) - 1] == c;
}
