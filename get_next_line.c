/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsurilla <bsurilla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 11:04:05 by bsurilla          #+#    #+#             */
/*   Updated: 2026/08/22 18:17:06 by bsurilla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*parked_buffer;
	char		*tmp_buffer;
	char		*line;
	
	if (!parked_buffer)
	{
		parked_buffer = malloc(1);
		if (!parked_buffer)
			return (NULL);
		parked_buffer[0] = '\0';
	}
	tmp_buffer = malloc(BUFFER_SIZE + 1);
	if (!tmp_buffer)
		return (NULL);
	parked_buffer = read_until(fd, parked_buffer, tmp_buffer);
	if (!parked_buffer)
		return (NULL);
	line = process_parked(&parked_buffer);
	return (line);
}

char	*add_buffer(char *parked, char *tmp_buffer)
{
	int 	i;
	int		c;
	char 	*parking;
	
	i = 0;
	parking = malloc(buff_len(parked, '\0') + buff_len(tmp_buffer, '\0') + 1);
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
	while (tmp_buffer[c])
	{
		parking[i + c] = tmp_buffer[c];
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

char	*read_until(int fd, char *parked, char *tmp)
{
	ssize_t	read_bytes;
	
	while (check_nl(parked) == 0)
	{
		read_bytes = read(fd, tmp, BUFFER_SIZE);
		if (read_bytes < 0)
		{	
			free(tmp);
			free(parked);
			return (NULL);
		}
		if (read_bytes == 0)
			break;
		tmp[read_bytes] = '\0';
		parked = add_buffer(parked, tmp);
		if(!parked)
		{
			free(tmp);
			return (NULL);
		}
	}
	free(tmp);
	return (parked);
}
