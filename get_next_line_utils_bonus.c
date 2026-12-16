/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:55:59 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/15 19:56:00 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	max(size_t a, size_t b)
{
	if (a > b)
		return (a);
	return (b);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	const unsigned char	*uc_src;
	unsigned char		*uc_dest;
	size_t				i;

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

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*t_dest;
	const unsigned char	*t_src;

	if (dest == src || n == 0)
		return (dest);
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
		ft_memcpy(t_dest, t_src, n);
	return (dest);
}

static t_meta	*add_meta(t_meta **lst, int fd)
{
	t_meta	*new;

	new = malloc(sizeof(t_meta));
	if (!new)
	{
		return (NULL);
	}
	new->fd = fd;
	new->buff = NULL;
	new->size = 0;
	new->cap = 0;
	new->start = 0;
	new->next = *lst;
	*lst = new;
	return (new);
}

t_meta	*get_meta(t_meta **list, int fd)
{
	t_meta	*head;
	t_meta	*current;
	t_meta	*prev;

	head = *list;
	current = *list;
	prev = *list;
	while (current)
	{
		if (current->fd == fd)
		{
			if (current != head)
			{
				prev->next = current->next;
				current->next = head;
				*list = current;
			}
			return (current);
		}
		prev = current;
		current = current->next;
	}
	return (add_meta(list, fd));
}
