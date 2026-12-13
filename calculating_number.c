#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "header.h"

void print_word(char *word);
int string_length(char *str);
void reverse_string(char *str);
char    *find_word(char *number,
        t_number_word_pair *entries, int count);

void number_to_string(int number, char *str)
{
  int i;
  int temp;
  
  i = 0;
  temp = number;
  if (temp == 0)
  str[i++] = '0';
  while (temp > 0)
  {
    str[i++] = (temp % 10) + '0';
    temp = temp / 10;
  }
  str[i] = '\0';
  reverse_string(str);
}

void reverse_string(char *str)
{
  int start;
  int end;
  char temp;
  
  start = 0;
  end = string_length(str) - 1;
  while (start < end)
  {
    temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    start++;
    end--;
  }
}

void convert_remainder(int number,
        t_number_word_pair *entries, int count)
{
    char    *word;
    char    number_string[4];
    int     tens;

    if (number <= 19)
    {
        number_to_string(number, number_string);
        word = find_word(number_string, entries, count);
        print_word(word);
    }
    else
    {
        tens = (number / 10) * 10;
        number_to_string(tens, number_string);
        word = find_word(number_string, entries, count);
        print_word(word);
        if (number % 10 != 0)
        {
            number_to_string(number % 10, number_string);
            word = find_word(number_string, entries, count);
            print_word(word);
        }
    }
}