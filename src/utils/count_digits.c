int count_digits(int number)
{
    int i = 0;

    if (number == 0)
        return 1;
    while (number > 0) {
        i++;
        number = number / 10;
    }
    return i;
}
