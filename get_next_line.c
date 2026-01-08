/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: charles <charles@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 12:03:20 by charles           #+#    #+#             */
/*   Updated: 2026/01/08 12:03:25 by charles          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	new_stash = ft_strjoin(stash, temp_str);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	free(stash);
	stash = new_stash;
	return (stash);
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

char	*get_next_line(int fd)
{
	//char	temp_str[BUFFER_SIZE + 1];
	static char	*stash;
	char	*line;
	//char	*new_stash;
	//int	i;
	
	//new_stash = NULL;
	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
    	return (NULL);
	stash = read_and_update_stash(fd, stash);
	if (!stash)
		return (NULL);
	
	/* https://chatgpt.com/s/t_6956c1b8b2188191855e8dd7ab4fb28d
	// the link explains why the extract_line_from_stash() is **stash and not *stash
	// We need to be able to free the static pointer and reassign it a value
	// We dont just need the value/memory that static pointer is pointing because it wont 
	// allow us to reassign another memory/value to it after freeing it*/
	line = extract_line_from_stash(&stash);
    return line;
}


