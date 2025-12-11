#ifndef GNL_H
#define GNL_H

#ifndef BSIZE
#define BSIZE  69
#endif

#include <stdlib.h>
#include <unistd.h>

size_t ft_strlen(const char *s); 
ssize_t ft_strchr(const char *s, int c ); 
char *ft_strdup(const char *s);
char *ft_strndup(const char *s, size_t n ) ;
char *ft_strjoin( char *s1,  char *s2);
char *gnl(int fd); 
#endif