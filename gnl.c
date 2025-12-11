#include "gnl.h"

static void *ft_cleanup(char **buffer) 
{
    if(buffer && *buffer)
    {
        free(*buffer); 
        *buffer = NULL; 
    }
    return (NULL);  
}


static char *ft_extractline(char **buffer)
{
    char     *line;
    char     *new_buffer; 
    ssize_t   newline_index; 
    
    if(!*buffer || !**buffer)
        return (NULL); 
        
    newline_index = ft_strchr(*buffer, '\n');
    if(newline_index == -1) {
        line = ft_strdup(*buffer); 
        ft_cleanup(buffer); 
        return (line); 
    } 
    
    line = ft_strndup(*buffer, newline_index + 1);
    new_buffer = ft_strdup(*buffer + newline_index + 1); 
    
    free(*buffer); 
    *buffer = new_buffer;
    if(!**buffer)
    {
        ft_cleanup(buffer); 
        return (line);
    }
    return (line); 
}

static char *ft_read_until_newline(int fd, char **buffer)
{
    char    *temp_buffer; 
    int     bytes_read; 

    temp_buffer = malloc(BSIZE + 1); 
    if(!temp_buffer)
        return (NULL); 
        
    bytes_read = 1; 
    while ((!*buffer || !ft_strchr(*buffer, '\n')) && bytes_read != 0)
    {
        bytes_read = read(fd, temp_buffer, BSIZE); 
        if(bytes_read == -1) 
        {
            free(temp_buffer); 
            ft_cleanup(buffer);
            return (NULL);
        }
        temp_buffer[bytes_read] = '\0'; 
        *buffer = ft_strjoin(*buffer, temp_buffer);
    }   
    free(temp_buffer); 
    return (*buffer);
}

char *gnl(int fd) 
{ 
    static char     *buffer; 
    char            *line; 

    if(fd < 0 || BSIZE <= 0 )
        return (NULL); 
    buffer = ft_read_until_newline(fd, &buffer);
    
    if(!buffer)
        return (NULL);
    line = ft_extractline(&buffer); 
    if(!line)
        return (ft_cleanup(&buffer));  
    return (line); 
}