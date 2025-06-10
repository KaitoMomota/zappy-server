int get_argc(char **argv)
{
    int count = 0;

    for (; *argv; argv++)
        count++;
    return count;
}
