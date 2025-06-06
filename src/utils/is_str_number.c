int is_str_num(char *str)
{
    for (; *str; str++) {
        if (!('0' <= *str && *str <= '9'))
            return 0;
    }
    return 1;
}
