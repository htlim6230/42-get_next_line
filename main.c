#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;
	int		line_num;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("Error opening file");
		return (1);
	}
	line_num = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("[%d] %s", line_num, line);
		if (line[0] == '\0' || line[ft_strlen(line) - 1] != '\n')
			printf("\n");
		free(line);
		line_num++;
	}
	close(fd);
	return (0);
}
