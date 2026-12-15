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

// static void *do_cleanup(t_meta *list){
// 	t_meta *current = list;
// 	while(current){
// 		t_meta *tmp = current->next;
// 		free(current->buff);
// 		free(current);
// 		current = tmp;
// 	}
// 	return NULL;
// }

static int read_and_join(t_meta *meta)
{
	char *tmp;
	ssize_t res;

	tmp = meta->buff;

	if (meta->len + BUFFER_SIZE > meta->cap)
	{
		if (((meta->len - meta->start) + BUFFER_SIZE) <= meta->cap)
		{
			ft_memcpy(meta->buff, meta->buff + meta->start, meta->len);
			meta->len = meta->len - meta->start;
			meta->start = 0;
		}
		else
		{
			meta->cap = max(meta->cap + BUFFER_SIZE, meta->len * 2);
			tmp = malloc(meta->cap);
			if (!tmp)
				return (-1);
			ft_memcpy(tmp, meta->buff + meta->start, meta->len);
			free(meta->buff);
			meta->buff = tmp;
			meta->start = 0;
		}
	}

	res = read(meta->fd, (char *)(tmp + meta->len), BUFFER_SIZE);
	if (res > 0)
	{
		meta->len += res;
	}
	return (res);
}

static char *retrieve_line(t_meta *meta, size_t line_len)
{
	char *line;

	line = malloc(line_len + 1);
	if (!line)
		// free_meta()
		return (NULL);
	ft_memmove(line, meta->buff + meta->start, line_len);
	line[line_len] = '\0';
	meta->start = meta->start + line_len;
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
		while (index < meta->len)
		{
			if (meta->buff[index] == '\n')
				return (retrieve_line(meta, index + 1));
			index++;
		}
		res = read_and_join(meta);
		if (res <= 0)
		{
			if (meta->len == 0 || res < 0)
				return (free_meta(&list));
			return (retrieve_line(meta, index));
		}
	}
}