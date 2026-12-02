/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-asso <ael-asso@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:38:31 by ael-asso          #+#    #+#             */
/*   Updated: 2026/12/02 12:29:59 by ael-asso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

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

char	*get_next_line(int fd);
t_chunk	*create_chunk(const char *buffer, size_t n);
void	append_chunk(t_chunk **head, t_chunk **tail, t_chunk *new_chunk);
void	remove_chunk(t_chunk **head, t_chunk **tail);
char	*extract_line(t_chunk **head, t_chunk **tail);
size_t	line_length(t_chunk *head, int *found_newline);

#endif