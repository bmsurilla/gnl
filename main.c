#include <fcntl.h>
#include "get_next_line.h"
#include <stdio.h>

int	main()
{
	int 	fd;
	char	*result;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (0);
	result = get_next_line(fd);
	printf("%s", result);
	free(result);
	close(fd);
}