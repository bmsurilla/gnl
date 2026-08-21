/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsurilla <bsurilla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 11:04:05 by bsurilla          #+#    #+#             */
/*   Updated: 2026/08/22 00:55:14 by bsurilla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*parked_buffer;
	ssize_t		read_bytes;
	char		*buffer;
	char		*line;
	
	if (!parked_buffer)
	{
		parked_buffer = malloc(1);
		if (!parked_buffer)
			return (NULL);
		parked_buffer[0] = '\0';
	}
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (check_nl(parked_buffer) == 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes < 0)
		{	
			free(buffer);
			free(parked_buffer);
			return (NULL);
		}
		if (read_bytes == 0)
			break;
		buffer[read_bytes] = '\0';
		parked_buffer = add_buffer(parked_buffer, buffer);
		if(!parked_buffer)
		{
			free(buffer);
			return (NULL);
		}
	}
	free(buffer);
	if (parked_buffer[0] == '\0')
	{
		free(parked_buffer);
		parked_buffer = NULL;
		return (NULL);
	}
	line = current_line(parked_buffer);
	if (!line)
	{
		free(parked_buffer);
		parked_buffer = NULL;
		return (NULL);
	}
	parked_buffer = leftover(parked_buffer, line);
	if (!parked_buffer)
	{
		free(line);
		return (NULL);
	}
	return (line);
}

char	*add_buffer(char *parked, char *new_buffer)
{
	int 	i;
	int		c;
	char 	*parking;
	
	i = 0;
	parking = malloc(buff_len(parked, '\0') + buff_len(new_buffer, '\0') + 1);
	if (!parking)
	{
		free(parked);
		return (NULL);
	}
	while (parked[i])
	{
		parking[i] = parked[i];
		i++;
	}
	c = 0;
	while (new_buffer[c])
	{
		parking[i + c] = new_buffer[c];
		c++;
	}
	parking[i + c] = '\0';
	free(parked);
	return (parking);
}

char	*current_line(char *parked)
{
	int		i;
	size_t	l_size;
	char	*line;
	
	if (check_nl(parked) == 1)
		l_size = buff_len(parked, '\n') + 1;
	else
		l_size = buff_len(parked, '\n');
	line = malloc(l_size + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < (int)l_size)
	{
		line[i] = parked[i];
		i++;
	}
	line[i] = '\0';
	return (line);
} 

char	*leftover(char *parked, char *line)
{
	int		i;
	size_t	lo_size;
	size_t	l_size;
	char	*leftover;
	
	l_size = buff_len(line, '\0');
	lo_size = buff_len(parked, '\0') - l_size;
	leftover = malloc(lo_size + 1);
	if (!leftover)
	{
		free(parked);
		return (NULL);
	}
	i = 0;
	while (i < (int)lo_size)
	{
		leftover[i] = parked[l_size];
		i++;
		l_size++;
	}
	leftover[i] = '\0';
	free(parked);
	return (leftover);
}
