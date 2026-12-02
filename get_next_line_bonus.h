/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-asso <ael-asso@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:38:33 by ael-asso          #+#    #+#             */
/*   Updated: 2026/12/02 20:45:37 by ael-asso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_chunk
{
	char			*data;
	size_t			len;
	size_t			pos;
	struct s_chunk	*next;
}	t_chunk;

typedef struct s_fd_state
{
	int					fd;
	t_chunk				*head;
	t_chunk				*tail;
	int					eof;
	struct s_fd_state	*next;
}	t_fd_state;

char		*get_next_line(int fd);
t_chunk		*create_chunk(const char *buffer, size_t n);
void		append_chunk(t_chunk **head, t_chunk **tail, t_chunk *new_chunk);
void		remove_chunk(t_chunk **head, t_chunk **tail);
char		*extract_line(t_chunk **head, t_chunk **tail);
size_t		line_length(t_chunk *head, int *found_newline);

#endif
