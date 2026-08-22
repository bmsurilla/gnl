/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsurilla <bsurilla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 11:04:59 by bsurilla          #+#    #+#             */
/*   Updated: 2026/08/22 19:48:31 by bsurilla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
char	*add_buffer(char *parked, char *new_buffer);
char	*current_line(char *parked);
char	*leftover(char *parked, char *line);
char	*read_until(int fd, char *parked_buffer, char *tmp_buffer);

int		check_nl(char *buffer);
size_t	buff_len(char *buffer, char c);
char	*process_parked(char **parked);

#endif
