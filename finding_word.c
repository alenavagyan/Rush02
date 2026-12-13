#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "header.h"

int compare_strings(char *first, char *second);
void print_word(char *word);
void number_to_string(int number, char *str);
void convert_remainder(int number,
        t_number_word_pair *entries, int count);

char    *find_word(char *number,
        t_number_word_pair *entries, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        if (compare_strings(number, entries[i].number_str) == 0)
            return (entries[i].word_str);
        i++;
    }
    return (NULL);
}

int compare_strings(char *first, char *second)
{
    int i;

    i = 0;
    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i])
            return (1);
        i++;
    }
    if (first[i] != second[i])
        return (1);
    return (0);
}

int get_group_value(char *number, int start, int length)
{
    int value;
    int i;

    value = 0;
    i = 0;
    while (i < length)
    {
        value = value * 10 + number[start + i] - '0';
        i++;
    }
    return (value);
}

void convert_group(int number,
        t_number_word_pair *entries, int count)
{
    char    *word;
    char    number_string[4];
    int     hundreds;
    int     remainder;

    hundreds = number / 100;
    remainder = number % 100;
    if (hundreds > 0)
    {
        number_to_string(hundreds, number_string);
        word = find_word(number_string, entries, count);
        print_word(word);
        print_word(find_word("100", entries, count));
    }
    if (remainder > 0)
        convert_remainder(remainder, entries, count);
}