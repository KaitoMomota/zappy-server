#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "utilitary.h"

static int str_contains(char *str, char c)
{
    for (; *str; str++) {
        if (c == *str)
            return 1;
    }
    return 0;
}

static char get_last_char(char *str)
{
    if (!*str)
        return 0;
    return str[strlen(str) - 1];
}

static unsigned int count_elements(char *str, char *delims)
{
    int shouldAddLast = !str_contains(delims, get_last_char(str));
    int delimCount = 0;

    for (; *str; str++) {
        if (str_contains(delims, *str))
            delimCount++;
    }
    return (unsigned int) (delimCount + shouldAddLast);
}

static unsigned int get_current_element_size(char *strAdd, char *delims)
{
    int count = 0;

    for (; *strAdd && !str_contains(delims, *strAdd); strAdd++)
        count++;
    return (unsigned int) count;
}

static char **split_str(char *str, char *delims)
{
    unsigned int elementCount = count_elements(str, delims);
    char **array = malloc(sizeof(char *) * (elementCount + 1));
    char *arrayElement = 0;
    unsigned int elementLength = 0;
    int arrayIndex = 0;

    for (; *str && (*str + 1); arrayIndex++) {
        elementLength = get_current_element_size(str, delims);
        arrayElement = malloc(sizeof(char) * (elementLength + 1));
        for (int i = 0; *str && !str_contains(delims, *str); i++) {
            arrayElement[i] = *str;
            str++;
        }
        arrayElement[elementLength] = 0;
        array[arrayIndex] = arrayElement;
        while (*str && str_contains(delims, *str))
            str++;
    }
    array[arrayIndex] = 0;
    return array;
}

char **str_split(char *str, char *delims)
{
    while (str_contains(delims, *str))
        str++;
    if (!str)
        return 0;
    return split_str(str, delims);
}
