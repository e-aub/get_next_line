
#include "get_next_line.h"
#include <stdio.h>

int read_and_join(t_meta *meta)
{
    // printf("read and join\n");
    int size = meta->len;

    if (meta->len == 0)
    {
        size = BUFFER_SIZE;
    }
    else
    {
        size = meta->len * 2;
    }

    char *tmp = malloc(size + 1);
    if (!tmp)
    {
        return 0;
    }

    ssize_t res = read(meta->fd, (tmp + meta->len) - 1, BUFFER_SIZE);
    if (res > 0)
    {
        tmp[meta->len + res] = '\0';
    }

    size_t index = 0;
    while (index < meta->len)
    {
        tmp[index] = meta->buff[index];
        index++;
    }

    meta->buff = tmp;
    return res;
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
    const unsigned char *uc_src;
    unsigned char *uc_dest;
    size_t i;

    uc_src = src;
    uc_dest = dest;
    i = 0;
    while (i < n)
    {
        *uc_dest = *uc_src;
        uc_src++;
        uc_dest++;
        i++;
    }
    return (dest);
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
    unsigned char *t_dest;
    const unsigned char *t_src;

    if (dest == src || n == 0)
    {
        return (dest);
    }
    t_dest = (unsigned char *)dest;
    t_src = (const unsigned char *)src;
    if (src < dest)
    {
        while (n > 0)
        {
            n--;
            *(t_dest + n) = *(t_src + n);
        }
    }
    else
    {
        ft_memcpy(t_dest, t_src, n);
    }
    return (dest);
}

char *retrieve_line(t_meta *meta, size_t index)
{
    char *line = malloc(index + 1);
    printf("%lu\n", index + 1);
    printf("meta->buff: %s\n", meta->buff);

    return ft_memmove(line, meta->buff, index + 1);
}

char *get_next_line(int fd)
{
    static t_meta *table[MAX_FD];

    if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
    {
        return NULL;
    }
    if (!table[fd])
    {
        // printf("init\n");
        table[fd] = malloc(sizeof(t_meta));
        if (!table[fd])
        {
            return NULL;
        }

        table[fd]->buff = malloc(BUFFER_SIZE);
        if (!table[fd]->buff)
        {
            return NULL;
        }

        table[fd]->cap = BUFFER_SIZE;
        table[fd]->len = 0;
        table[fd]->fd = fd;
    }

    int index = 0;
    while (1)
    {
        while (table[fd]->buff[index])
        {
            if (table[fd]->buff[index] == '\n')
            {
                return retrieve_line(table[fd], index);
            }
            index++;
        }

        int res = read_and_join(table[fd]);
        if (res == 0)
        {
            return retrieve_line(table[fd], index);
        }
        else if (res < 0)
        {
            return NULL;
        }
    }
}
