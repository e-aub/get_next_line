
#include "get_next_line.h"
#include <stdio.h>
#include <errno.h>


int max(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}
int read_and_join(t_meta *meta)
{
    // ////printf("read and join\n");

    // if it doesent fit
    char *tmp;
    tmp =NULL;
    int should_cpy = 0;
    //printf("cap_before: %zu\n", meta->cap);
    //printf("len_before: %zu\n", meta->len);
    if (meta->len + BUFFER_SIZE + 1 > meta->cap)
    {
        
        meta->cap = max(meta->cap + BUFFER_SIZE + 1, meta->len * 2 + 1);
        if (meta->len + BUFFER_SIZE + 1 > meta->cap){
            //printf(".........................doesent fit after grow\n");
        }
        
        tmp = malloc(meta->cap);
        if (!tmp)
        {
            return -1;
        }
        should_cpy = 1;
    }else{
        tmp = meta->buff;
    }

    

    size_t tmp_len = meta->len;
    ssize_t res = read(meta->fd, (char *)(tmp + meta->len), BUFFER_SIZE);
    if(res == -1){
        //printf("buff: %s\n", meta->buff);
        //printf("tmp + len: %s\n", (char *)(tmp + meta->len));
        //printf("length: %zu\n", meta->len);
        //printf("cap: %zu\n", meta->cap);
        perror("read failed");
    }
    if (res > 0)
    {   

        meta->len += res;
        tmp[meta->len] = '\0';

        if (should_cpy)
        {
            size_t index = 0;
            while (index < tmp_len)
            {
                //printf("%c\n", tmp[index]);
                tmp[index] = meta->buff[index];
                index++;
            }
            //printf("cap_after_grow: %zu\n", meta->cap);
            //printf("len__after_grow: %zu\n", meta->len);
        }

        meta->buff = tmp;
    }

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
    // //printf("memmove_src: %s\n", (char *)src);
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
    // //printf("%lu\n", index + 1);
    // //printf("meta->buff: %s\n", meta->buff);
    ft_memmove(line, meta->buff, index + 1);
    ft_memmove(meta->buff, meta->buff + index + 1, meta->len + 1);
    meta->len = meta->len - (index + 1);
    return line;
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
        // ////printf("init\n");
        table[fd] = malloc(sizeof(t_meta));
        if (!table[fd])
        {
            return NULL;
        }

        table[fd]->buff = NULL;

        table[fd]->cap = 0;
        table[fd]->len = 0;
        table[fd]->fd = fd;
    }

    int index = 0;
    while (1)
    {
        while (table[fd]->buff && table[fd]->buff[index])
        {
            if (table[fd]->buff[index] == '\n')
            {
                //printf("---------->this one\n");
                //printf("len_before_return_line: %zu\n", table[fd]->len);

                char *res =  retrieve_line(table[fd], index);
                //printf("len_after_return_line: %zu\n", table[fd]->len);
                return res;
            }
            index++;
        }

        int res = read_and_join(table[fd]);
        if (res == 0)
        {
            //printf("---------->that one\n");
            return retrieve_line(table[fd], index);
        }
        else if (res < 0)
        {
            //printf("---------->because of read\n");
            return NULL;
        }
    }
}
