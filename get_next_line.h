#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H


#include <stdio.h>
#include <fcntl.h>    // for open() and O_RDONLY
#include <unistd.h>   // for read() and close()
#include <sys/types.h> // for ssize_t
#include <stdlib.h>

char *join_and_free(char *stash, char *temp_str);
char *read_and_update_stash(int fd, char *stash);
char *extract_line_from_stash(char **stash);
char	*ft_strchr(const char *s, int c);
char	*ft_strdup(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*get_next_line(int fd);
size_t	ft_strlen(const char *str);

#endif

#ifndef	BUFFER_SIZE
#define BUFFER_SIZE 5
#endif