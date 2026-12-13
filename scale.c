#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "header.h"

int get_file_size(char *filepath);
void print_word(char *word);
char  *read_dict_to_heap(char *filepath, int file_size);
int parse_dictionary(char *content,
        t_number_word_pair *entries, int capacity);
int string_length(char *str);
char    *find_word(char *number,
        t_number_word_pair *entries, int count);
int compare_strings(char *first, char *second);
int get_group_value(char *number, int start, int length);
void convert_group(int number,
        t_number_word_pair *entries, int count);
int string_to_number(char *str, int length);

void print_scale(int group_position,
        t_number_word_pair *entries, int count)
{
    char scale_string[38];
    int i;

    if (group_position == 0)
        return;
    scale_string[0] = '1';
    i = 1;
    while (i <= group_position * 3)
    {
        scale_string[i] = '0';
        i++;
    }
    scale_string[i] = '\0';
    print_word(find_word(scale_string, entries, count));
}