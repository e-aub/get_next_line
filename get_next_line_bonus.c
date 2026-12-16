/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:55:53 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/16 16:08:15 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*free_meta(t_meta **list)
{
	t_meta	*node;

	node = *list;
	*list = node->next;
	free(node->buff);
	free(node);
	return (NULL);
}

static int	grow(t_meta *meta)
{
	size_t	new_size;
	char	*tmp;

	if ((meta->size + BUFFER_SIZE) <= meta->cap)
		ft_memmove(meta->buff, meta->buff + meta->start, meta->size);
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
		if (meta->buff)
			ft_memcpy(tmp, meta->buff + meta->start, meta->size);
		free(meta->buff);
		meta->buff = tmp;
	}
	meta->start = 0;
	return (1);
}

static int	read_and_join(t_meta *meta)
{
	ssize_t	res;

	if (BUFFER_SIZE <= 0)
		return (-1);
	if (meta->size + meta->start + BUFFER_SIZE > meta->cap)
	{
		if (grow(meta) == -1)
			return (-1);
	}
	res = read(meta->fd, (char *)(meta->buff + meta->start + meta->size),
			BUFFER_SIZE);
	if (res > 0)
	{
		meta->size += res;
	}
	return (res);
}

static char	*retrieve_line(t_meta **list, size_t line_len)
{
	char	*line;
	t_meta	*meta;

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

char	*get_next_line(int fd)
{
	static t_meta	*head;
	size_t			index;
	int				res;

	if (fd < 0 || BUFFER_SIZE <= 0 || !get_meta(&head, fd))
		return (NULL);
	index = 0;
	while (1)
	{
		while (index < head->size)
		{
			if (head->buff[head->start + index] == '\n')
				return (retrieve_line(&head, index + 1));
			index++;
		}
		res = read_and_join(head);
		if (res <= 0)
		{
			if (head->size == 0 || res < 0)
				return (free_meta(&head));
			return (retrieve_line(&head, index));
		}
	}
}
