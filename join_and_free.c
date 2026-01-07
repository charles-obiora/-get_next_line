#include "get_next_line.h"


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
