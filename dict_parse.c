#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_number_word_pair
{
	char	*number_str;
	char	*word_str;
}	t_number_word_pair;

void	trim_trailing_spaces(char *start, char *end)
{
	while (end > start && (*(end - 1) == ' ' || *(end - 1) == '\t'))
	{
		end--;
		*end = '\0';
	}
}

char	*parse_single_line(char *cursor, t_number_word_pair *entry)
{
	char	*num_end;
	while (*cursor == ' ' || *cursor == '\t')
		cursor++;
	entry->number_str = cursor;
	while (*cursor >= '0' && *cursor <= '9')
		cursor++;
	num_end = cursor;
	while (*cursor == ' ' || *cursor == '\t')
		cursor++;
	if (*cursor != ':')
		return (NULL);
	*num_end = '\0';
	cursor++;
	while (*cursor == ' ' || *cursor == '\t')
		cursor++;
	entry->word_str = cursor;
	while (*cursor != '\n' && *cursor != '\0')
		cursor++;
	if (*cursor == '\n')
	{
		*cursor = '\0';
		trim_trailing_spaces(entry->word_str, cursor);
		return (cursor + 1);
	}
	trim_trailing_spaces(entry->word_str, cursor);
	return (cursor);
}

int parse_dictionary(char *content,
        t_number_word_pair *entries, int capacity)
{
    char    *cursor;
    int     count;

    cursor = content;
    count = 0;
    while (*cursor != '\0')
    {
        if (*cursor == '\n')
            cursor++;
        else
        {
            if (count >= capacity)
                return (-1);
            cursor = parse_single_line(cursor, &entries[count]);
            if (cursor == NULL)
                return (-1);
            count++;
        }
    }
    return (count);
}