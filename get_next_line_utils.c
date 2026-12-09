/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-asso <ael-asso@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:37:45 by ael-asso          #+#    #+#             */
/*   Updated: 2026/12/09 16:28:47 by ael-asso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

t_chunk	*create_chunk(const char *buffer, size_t n)
{
	t_chunk	*chunk;
	size_t	i;

	chunk = malloc(sizeof(t_chunk));
	if (!chunk)
		return (NULL);
	chunk->data = malloc(n);
	if (!chunk->data)
	{
		free(chunk);
		return (NULL);
	}
	i = 0;
	while (i < n)
	{
		chunk->data[i] = buffer[i];
		i++;
	}
	chunk->len = n;
	chunk->pos = 0;
	chunk->next = NULL;
	return (chunk);
}

void	append_chunk(t_chunk **head, t_chunk **tail, t_chunk *new_chunk)
{
	if (!*head)
		*head = new_chunk;
	else
		(*tail)->next = new_chunk;
	*tail = new_chunk;
}

size_t	line_length(t_chunk *head, int *found_newline)
{
	size_t	len;
	size_t	i;

	len = 0;
	if (found_newline)
		*found_newline = 0;
	while (head)
	{
		i = head->pos;
		while (i < head->len)
		{
			len++;
			if (head->data[i] == '\n')
			{
				if (found_newline)
					*found_newline = 1;
				return (len);
			}
			i++;
		}
		head = head->next;
	}
	return (len);
}

void	remove_chunk(t_chunk **head, t_chunk **tail)
{
	t_chunk	*old;

	if (!*head)
		return ;
	old = *head;
	*head = old->next;
	if (!*head)
		*tail = NULL;
	free(old->data);
	free(old);
}

char	*extract_line(t_chunk **head, t_chunk **tail)
{
	char	*line;
	size_t	len;
	size_t	i;
	int		found;

	len = line_length(*head, &found);
	if (len == 0)
		return (NULL);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len && *head)
	{
		line[i] = (*head)->data[(*head)->pos];
		(*head)->pos++;
		i++;
		if (*head && (*head)->pos == (*head)->len)
			remove_chunk(head, tail);
	}
	line[i] = '\0';
	return (line);
}
