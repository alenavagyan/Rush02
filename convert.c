#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "header.h"

int string_length(char *str)
{
    int length;

    length = 0;
    while (str[length] != '\0')
        length++;
    return (length);
}

void print_word(char *word)
{
    if (word == NULL)
        return;
    write(1, word, string_length(word));
    write(1, " ", 1);
}