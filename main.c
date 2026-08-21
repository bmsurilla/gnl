#include <fcntl.h>
#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*result;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	result = get_next_line(fd);
	while (result)
	{
		printf("%s", result);
		free(result);
		result = get_next_line(fd);
	}
	close(fd);
	return (0);
}