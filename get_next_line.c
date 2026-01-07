#include "get_next_line.h"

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


