#include "get_next_line.h"

// ...existing code...
/* char *read_and_update_stash(int fd, char *stash)
{
    char	buffer[BUFFER_SIZE + 1];
    ssize_t	bytes;

    bytes = 0;
    if (!stash)
    {
        stash = ft_strdup("");
        if (!stash)
            return (NULL);
    }
    while (!ft_strchr(stash, '\n') && (bytes = read(fd, buffer, BUFFER_SIZE)) > 0)
    {
        buffer[bytes] = '\0';
        stash = join_and_free(stash, buffer);
        if (!stash)
            return (NULL);
    }
    if (bytes < 0)
    {
        free(stash);
        return (NULL);
    }
    return (stash);
} */
// ...existing code...

char *read_and_update_stash(int fd, char *stash)
{
    char buffer[BUFFER_SIZE + 1];
    ssize_t bytes;

    bytes= 0;
    while ((!stash || !ft_strchr(stash, '\n')) && (bytes = read(fd, buffer, BUFFER_SIZE)) > 0)
    {
        buffer[bytes] = '\0';
        stash = join_and_free(stash, buffer);
        if (!stash)
            return NULL;
    }
    if (bytes < 0)
    {
        free(stash);
        return NULL;
    }
    return stash;
}

/* int	main(void)
{
	char	*line;
	int		fd;
	
	fd = open("tester.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)))
	{
		write(1, line, ft_strlen(line));
		free(line);
	}
	close(fd);
	return (0);
} */
