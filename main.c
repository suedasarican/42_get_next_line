#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
	{
		printf("Kullanim: ./a.out <dosya_adi | invalid | stdin>\n");
		return (1);
	}

	if (strcmp(argv[1], "invalid") == 0)
		fd = 42; 
	
	else if (strcmp(argv[1], "stdin") == 0)
		fd = 0; 
	
	else
		fd = open(argv[1], O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}

	if (fd > 2)
		close(fd);
	return (0);
}
