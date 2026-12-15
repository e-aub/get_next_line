#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H

#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif

typedef struct s_meta
{
    int fd;
    char *buff;
    size_t size;
    size_t cap;
    size_t start;
    struct s_meta *next;
} t_meta;

char *get_next_line(int fd);
void *ft_memcpy(void *dest, const void *src, size_t n);
void *ft_memmove(void *dest, const void *src, size_t n);
size_t max(size_t a, size_t b);
t_meta *get_meta(t_meta **list, int fd);

#endif