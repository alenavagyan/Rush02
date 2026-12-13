#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int get_file_size(char *filepath)
{
  int file;
  int total_bytes;
  int bytes_read;
  char temp_buffer[1024];

  file = open(filepath, O_RDONLY);
  if (file < 0)
    return (-1);
  total_bytes = 0;
  bytes_read = read(file, temp_buffer, 1024);
  while (bytes_read > 0)
  {
    total_bytes += bytes_read;
    bytes_read = read(file, temp_buffer, 1024);
  }
  close(file);
  if (bytes_read < 0)
    return (-1);
  return (total_bytes);  
}

char  *read_dict_to_heap(char *filepath, int file_size)
{
  int file;
  int bytes_read;
  char *dictionary_content;

  dictionary_content = malloc(sizeof(char) * (file_size + 1));
  if (!dictionary_content)
    return (NULL);
  file = open(filepath, O_RDONLY);
  if (file < 0)
  {
    free(dictionary_content);
    return (NULL);
  }
  bytes_read = read(file, dictionary_content, file_size);
  close(file);
  if (bytes_read < 0)
  {
    free(dictionary_content);
    return (NULL);
  }
  dictionary_content[bytes_read] = '\0';
  return (dictionary_content);
}

