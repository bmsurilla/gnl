/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsurilla <bsurilla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 11:04:05 by bsurilla          #+#    #+#             */
/*   Updated: 2026/08/21 14:08:43 by bsurilla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	ssize_t	read_bytes;
	char	*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read_bytes = read(fd, buffer, BUFFER_SIZE);
	if (read_bytes < 0)
	{
		free(buffer);
		return (NULL);
	}
	buffer[read_bytes] = '\0';
	return (buffer);
}
char	*complete_line(char *parked_buffer, char *new_buffer)
{
	int 	i;
	int		c;
	char 	*line;
	
	i = 0;
	line = malloc(buffer_len(parked_buffer) + buffer_len(new_buffer) + 1);
	if (!line)
	{
		free(parked_buffer);
		return (NULL);
	}
	while (parked_buffer[i])
	{
		line[i] = parked_buffer[i];
		i++;
	}
	c = 0;
	while (new_buffer[c])
	{
		line[i + c] = new_buffer[c];
		c++;
	}
	line[i + c] = '\0';
	free(parked_buffer);
	return (line);
}
