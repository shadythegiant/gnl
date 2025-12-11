#include "gnl.h"


char *ft_strndup(const char *s, size_t n ) 
{
	size_t	i; 
	char	*dup; 

	i = 0; 
	dup = (char *)malloc(n + 1);  
	if(!dup)
		return (NULL);
	while (i < n)
	{
		dup[i] = s[i]; 
		i++; 
	}	 
	dup[i] = '\0'; 
	return (dup); 
}

ssize_t ft_strchr(const char *s, int c )
{
	size_t	index; 
	if(!s)
		return (-1); 
	index = 0; 
	while(s[index] && s[index] != (char )c)
		index++; 
	if(s[index] == (char )c)
		return (index); 
	return (-1); 		
}


size_t ft_strlen(const char *s) 
{
	size_t len; 
	len = 0; 

	while(*s++)
		len++; 
	return (len); 	
}

char *ft_strjoin( char *s1,  char *s2) 
{
	size_t 		i; 
	size_t		j;  
	char		*joined_str;

	if(!s1) 
	{
		s1 = (char *)malloc(1); 
		s1[0] = '\0'; 
	}
	if(!s2) 
		return (NULL); 
	joined_str = (char *)malloc(ft_strlen(s1) + ft_strlen(s2) + 1); 
	if(!joined_str)
	{
		free(s1); 
		return (NULL); 
	}
	i = -1; 
	while(s1[++i]) 
	{
		joined_str[i] = s1[i]; 
	}
	j = 0; 
	while(s2[j])
	{
		joined_str[i++] = s2[j++];  
	}
	joined_str[i] = '\0'; 
	free(s1); 
	return (joined_str); 
}

char *ft_strdup(const char *s)
{
    int     i;
    int     len;
    char    *dup;

    len = 0;
    while (s[len])
        len++;
    dup = (char *)malloc(sizeof(char) * (len + 1));
    if (!dup)
        return (NULL);
    i = 0;
    while (s[i])
    {
        dup[i] = s[i];
        i++;
    }
    dup[i] = '\0';
    return (dup);
}