#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "header.h"

int string_to_number(char *str, int length)
{
    int number;
    int i;

    number = 0;
    i = 0;
    while (i < length)
    {
        number = number * 10 + (str[i] - '0');
        i++;
    }
    return (number);
}