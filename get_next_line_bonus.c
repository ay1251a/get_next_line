/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-asso <ael-asso@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:38:23 by ael-asso          #+#    #+#             */
/*   Updated: 2026/12/09 16:31:26 by ael-asso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_fd_state	*find_state(t_fd_state **states, int fd)
{
	t_fd_state	*state;

	state = *states;
	while (state)
	{
		if (state->fd == fd)
			return (state);
		state = state->next;
	}
	state = malloc(sizeof(t_fd_state));
	if (!state)
		return (NULL);
	state->fd = fd;
	state->head = NULL;
	state->tail = NULL;
	state->eof = 0;
	state->next = *states;
	*states = state;
	return (state);
}

static void	remove_state(t_fd_state **states, t_fd_state *target)
{
	t_fd_state	**current;

	current = states;
	while (*current && *current != target)
		current = &(*current)->next;
	if (!*current)
		return ;
	*current = target->next;
	while (target->head)
		remove_chunk(&target->head, &target->tail);
	free(target);
}

static ssize_t	read_chunk(int fd, t_fd_state *state)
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
			append_chunk(&state->head, &state->tail, new_chunk);
	}
	free(buffer);
	return (b_read);
}

static int	fill_until_newline(int fd, t_fd_state *state)
{
	ssize_t	b_read;
	int		found_newline;

	line_length(state->head, &found_newline);
	while (!found_newline && !state->eof)
	{
		b_read = read_chunk(fd, state);
		if (b_read < 0)
			return (-1);
		if (b_read == 0)
			state->eof = 1;
		else
			line_length(state->head, &found_newline);
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static t_fd_state	*states;
	t_fd_state			*state;
	char				*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		state = find_state(&states, fd);
		if (state)
			remove_state(&states, state);
		return (NULL);
	}
	state = find_state(&states, fd);
	if (!state)
		return (NULL);
	if (fill_until_newline(fd, state) < 0 || !state->head)
	{
		remove_state(&states, state);
		return (NULL);
	}
	line = extract_line(&state->head, &state->tail);
	if ((!line && state->head) || (!state->head && state->eof))
		remove_state(&states, state);
	return (line);
}
