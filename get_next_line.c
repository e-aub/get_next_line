#include "get_next_line.h"

static char *free_meta(t_meta **list)
{
	t_meta *node;

	node = *list;
	*list = node->next;
	free(node->buff);
	free(node);
	return (NULL);
}

static int grow(t_meta *meta)
{
	size_t new_size;
	char *tmp;

	tmp = meta->buff;

	if ((meta->size + BUFFER_SIZE) <= meta->cap)
	{
		ft_memcpy(meta->buff, meta->buff + meta->start, meta->size);
		meta->start = 0;
	}
	else
	{
		new_size = max(meta->cap + BUFFER_SIZE, meta->size * 2);
		tmp = malloc(new_size);
		if (!tmp)
		{
			new_size = meta->size + BUFFER_SIZE;
			tmp = malloc(new_size);
			if (!tmp)
				return (-1);
		}
		meta->cap = new_size;
		ft_memmove(tmp, meta->buff + meta->start, meta->size);
		free(meta->buff);
		meta->buff = tmp;
		meta->start = 0;
	}
	return 0;
}
static int read_and_join(t_meta *meta)
{
	ssize_t res;

	if (meta->size + meta->start + BUFFER_SIZE > meta->cap)
	{
		if (grow(meta) == -1)
			return -1;
	}

	res = read(meta->fd, (char *)(meta->buff + meta->start + meta->size), BUFFER_SIZE);
	if (res > 0)
	{
		meta->size += res;
	}
	return (res);
}

static char *retrieve_line(t_meta **list, size_t line_len)
{
	char *line;
	t_meta *meta;

	meta = *list;
	line = malloc(line_len + 1);
	if (!line)
	{
		free_meta(list);
		return (NULL);
	}

	ft_memmove(line, meta->buff + meta->start, line_len);
	line[line_len] = '\0';
	meta->start = meta->start + line_len;
	meta->size = meta->size - line_len;
	return (line);
}

char *get_next_line(int fd)
{
	static t_meta *list;
	t_meta *meta;
	size_t index;
	int res;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);

	meta = get_meta(&list, fd);
	if (!meta)
	{
		return NULL;
	}
	index = 0;
	while (1)
	{
		while (index < meta->size)
		{
			if (meta->buff[meta->start + index] == '\n')
				return (retrieve_line(&list, index + 1));
			index++;
		}
		res = read_and_join(meta);
		if (res <= 0)
		{
			if (meta->size == 0 || res < 0)
				return (free_meta(&list));
			return (retrieve_line(&list, index));
		}
	}
}