#include "get_next_line.h"


static char	*free_meta(t_meta **list)
{
	t_meta	*node;

	node = *list;
	*list = node->next;
	free(node->buff);
	free(node);
	return (NULL);
}

static int	read_and_join(t_meta *meta)
{
	char	*tmp;
	int		should_cpy;
	ssize_t	res;

	should_cpy = 0;
	if (meta->len + BUFFER_SIZE + 1 > meta->cap)
	{
		meta->cap = max(meta->cap + BUFFER_SIZE + 1, meta->len * 2 + 1);
		tmp = malloc(meta->cap);
		if (!tmp)
			return (-1);
		should_cpy = 1;
	}
	else
		tmp = meta->buff;
	res = read(meta->fd, (char *)(tmp + meta->len), BUFFER_SIZE);
	if (res > 0)
	{
		if (should_cpy)
			ft_memcpy(tmp, meta->buff, meta->len);
		meta->len += res;
		tmp[meta->len] = '\0';
		meta->buff = tmp;
	}
	return (res);
}

static char	*retrieve_line(t_meta *meta, size_t line_len)
{
	char	*line;

	line = malloc(line_len + 1);
	if (!line)
		return (NULL);
	ft_memmove(line, meta->buff, line_len);
	line[line_len] = '\0';
	ft_memmove(meta->buff, meta->buff + line_len, meta->len - line_len);
	meta->len -= line_len;
	meta->buff[meta->len] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	static t_meta	*list;
    t_meta          *meta;
	int				index;
	int				res;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	
    meta = get_meta(&list, fd);
    if(!meta){
        return NULL;
    }
	index = 0;
	while (1)
	{
		while (meta->buff && meta->buff[index])
		{
			if (meta->buff[index] == '\n')
				return (retrieve_line(meta, index + 1));
			index++;
		}
		res = read_and_join(meta);
		if (res <= 0)
		{
			if (meta->len == 0 || res < 0)
				return (free_meta(list));
			return (retrieve_line(meta, index));
		}
	}
}