#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include "gnl.h"

// Define test size: 5MB line (Adjust if your PC is super fast)
#define TEST_SIZE 5000000 

void create_heavy_file(const char *filename)
{
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror("Create"); exit(1); }

    printf("Creating a %d MB file... ", TEST_SIZE / 1000000);
    fflush(stdout);

    // Write 'A's in chunks to be fast
    char chunk[1024];
    memset(chunk, 'A', 1024);
    
    for (int i = 0; i < TEST_SIZE / 1024; i++)
        write(fd, chunk, 1024);
    
    write(fd, "\n", 1); // End with newline
    close(fd);
    printf("Done.\n");
}

int main(void)
{
    char    *line;
    int     fd;
    clock_t start, end;
    double  cpu_time_used;

    create_heavy_file("big_line.txt");

    fd = open("big_line.txt", O_RDONLY);
    
    printf("Starting GNL reading... (If this takes > 2 seconds, you fail)\n");
    
    start = clock(); // Start Timer
    
    line = gnl(fd); // READ THE GIANT LINE
    
    end = clock(); // Stop Timer
    
    if (line)
    {
        printf("Read successful. Length: %zu\n", strlen(line));
        free(line);
    }
    else
    {
        printf("GNL returned NULL unexpectedly!\n");
    }
    close(fd);

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("\n------------------------------------------------\n");
    printf("TIME ELAPSED: %f seconds\n", cpu_time_used);
    printf("------------------------------------------------\n");

    if (cpu_time_used > 2.0)
        printf("❌ RESULT: TIMEOUT (Too slow)\n");
    else
        printf("✅ RESULT: PASS (Acceptable speed)\n");

    return (0);
}