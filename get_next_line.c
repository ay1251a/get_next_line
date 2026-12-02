/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-asso <ael-asso@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:37:40 by ael-asso          #+#    #+#             */
/*   Updated: 2026/12/02 20:28:45 by ael-asso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	read_chunk(int fd, t_chunk **head, t_chunk **tail)
{
	char	*buffer;
	ssize_t	b_read;
	t_chunk	*new_chunk;

	buffer = malloc(BUFFER_SIZE);
	if (!buffer)
		return (-1);
	b_read = read(fd, buffer, BUFFER_SIZE);
	if (b_read > 0)
	{
		new_chunk = create_chunk(buffer, b_read);
		if (!new_chunk)
			b_read = -1;
		else
			append_chunk(head, tail, new_chunk);
	}
	free(buffer);
	return (b_read);
}

char	*get_next_line(int fd)
{
	static t_chunk	*head;
	static t_chunk	*tail;
	int				found_newline;
	ssize_t			b_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	found_newline = 0;
	line_length(head, &found_newline);
	while (!found_newline)
	{
		b_read = read_chunk(fd, &head, &tail);
		if (b_read < 0)
			return (NULL);
		if (b_read == 0)
			break ;
		line_length(tail, &found_newline);
	}
	return (extract_line(&head, &tail));
}
