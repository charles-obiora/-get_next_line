#include "get_next_line.h"

int	main(void)
{
	char	*line;
	int		fd;
	
	fd = open("tester.txt", O_RDONLY);
	/* if (fd < 0)
		return (1); */
	while ((line = get_next_line(fd)))
	{
		write(1, line, ft_strlen(line));
		free(line);
	}
	close(fd);
	return (0);
}