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
