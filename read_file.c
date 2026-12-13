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
        t_number_word_pair *entries, int count);

int main(int argc, char **argv)
{
  int file_size;
  char *dictionary_content;
	t_number_word_pair *entries;
	int entry_count;
	char *number_string;
	char *dictionary_path;

	dictionary_content = NULL;
	entries = NULL;

	if (argc == 2)
	{
			dictionary_path = "numbers.dict";
			number_string = argv[1];
	}
	else if (argc == 3)
	{
			dictionary_path = argv[1];
			number_string = argv[2];
	}
	else
			return (1);

	write(1, dictionary_path, string_length(dictionary_path));
	write(1, "\n", 1);

	file_size = get_file_size(dictionary_path);
	if (file_size < 0)
	{
			write(2, "Dict Error\n", 11);
			return (1);
	}

	entries = malloc(sizeof(t_number_word_pair) * (file_size + 1));
	if (!entries)
			return (1);

	dictionary_content = read_dict_to_heap(dictionary_path, file_size);
  if (!dictionary_content)
  {
    write(2, "Dict Error\n", 11);
    return (1);
  }
	write(1, "START\n", 6);
	if (!entries)
	{
			free(dictionary_content);
			return (1);
	}
	entry_count = parse_dictionary(dictionary_content,
        entries, file_size + 1);
	if (entry_count < 0)
	{
			write(2, "Dict Error\n", 11);
			free(entries);
			free(dictionary_content);
			return (1);
	}
	
	int number;
	int length;
	int group_length;
	int start;
	int starts[100];
	int lengths[100];
	int group_count;

	group_count = 0;
	length = string_length(number_string);
	start = length;

	while (start > 0)
	{
			group_length = 3;
			if (start < 3)
					group_length = start;
			start = start - group_length;
			starts[group_count] = start;
			lengths[group_count] = group_length;
			group_count++;
	}

	while (group_count > 0)
	{
			group_count--;
			number = string_to_number(number_string + starts[group_count],
							lengths[group_count]);
			if (number > 0)
			{
					convert_group(number, entries, entry_count);
					print_scale(group_count, entries, entry_count);
			}
	}
	write(1, "\n", 1);

	free(dictionary_content);
	free(entries);
	return (0);




	// int i;

	// i = 0;
	// while (i < entry_count)
	// {
	// 		write(1, entries[i].number_str,
	// 				string_length(entries[i].number_str));
	// 		write(1, " : ", 3);
	// 		write(1, entries[i].word_str,
	// 				string_length(entries[i].word_str));
	// 		write(1, "\n", 1);
	// 		i++;
	// }
  // write(1, dictionary_content, file_size);






	// char *result;

	// result = find_word("10", entries, entry_count);
	// if (result != NULL)
	// {
	// 		write(1, result, string_length(result));
	// 		write(1, "\n", 1);
	// }




	// convert_group(1, entries, entry_count);
	// print_word(find_word("1000", entries, entry_count));

	// convert_group(234, entries, entry_count);
	// write(1, "\n", 1);


}