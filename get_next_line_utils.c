#include "get_next_line.h"

char	*ft_strchr(const char *s, int c)
{
	unsigned int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)&s[i]);
	return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new_string;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	new_string = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!new_string)
		return (NULL);
	while (s1[i])
	{
		new_string[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		new_string[i + j] = s2[j];
		j++;
	}
	new_string[i + j] = '\0';
	return (new_string);
}

size_t	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		i++;
	}
	return (i);
}

static char	*empty_string(void)
{
	char	*str;

	str = malloc(1);
	if (!str)
		return (NULL);
	str[0] = '\0';
	return (str);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t			i;
	size_t			s_len;
	char			*substring;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= ft_strlen(s))
		return (empty_string());
	if (len > s_len - start)
		len = s_len - start;
	substring = malloc(len + 1);
	if (!substring)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substring[i] = s[start + i];
		i++;
	}
	substring[i] = '\0';
	return (substring);
}
char	*ft_strdup(const char *s)
{
	char	*new_string;
	size_t	i;

	i = 0;
	new_string = (char *) malloc(ft_strlen(s) + 1);
	if (!new_string)
		return (NULL);
	while (s[i])
	{
		new_string[i] = s[i];
		i++;
	}
	new_string[i] = '\0';
	return (new_string);
}

char *extract_line_from_stash(char **stash)
{
    char *line;
    char *new_stash;
    int i;

    if (!*stash || !**stash)
        return NULL;
    i = 0;
    while ((*stash)[i] && (*stash)[i] != '\n')
        i++;
    if ((*stash)[i] == '\n')
        i++;
    line = ft_substr(*stash, 0, i);
    new_stash = ft_strdup(*stash + i);
    free(*stash);
    *stash = new_stash;
    return line;
}

char *join_and_free(char *stash, char *temp_str)
{
	char	*new_stash;

	new_stash = NULL;
	if (!stash)
	{
		stash = ft_strdup(temp_str);
		if (!stash)
			return (NULL);
		return (stash);
	}
	// stash currently has a value so add the characters pointed to by temp_str to it
	new_stash = ft_strjoin(stash, temp_str);
	/* you have return null because even if the subsequent characters are printed it would be missing the characters
		that weren't printed when new_stash = ft_strjoin(stash, temp_str) fails */
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	free(stash);
	stash = new_stash;
	return (stash);
}

/* char *read_and_update_stash(int fd, char *stash)
{
    char buffer[BUFFER_SIZE + 1];
    ssize_t bytes;

    //bytes= 0;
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
} */

char *read_and_update_stash(int fd, char *stash)
{
    char    *buffer;
    ssize_t bytes;

    bytes = 1;
	buffer = malloc(BUFFER_SIZE + 1);
    while ((!stash || !ft_strchr(stash, '\n')) && bytes > 0)
    {
        bytes = read(fd, buffer, BUFFER_SIZE);
        if (bytes < 0)
        {
            free(stash);
			free(buffer);
            return NULL;
        }
        buffer[bytes] = '\0';
        stash = join_and_free(stash, buffer);
        if (!stash)
		{
			free(buffer);
			return NULL;
		}
            
    }
	free(buffer);
    return stash;
}

