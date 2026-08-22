/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsurilla <bsurilla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 11:04:38 by bsurilla          #+#    #+#             */
/*   Updated: 2026/08/22 18:12:08 by bsurilla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	check_nl(char *buffer)
{
	int	i;
	
	i = 0;
	while (buffer[i])
	{
		if (buffer[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

size_t	buff_len(char *buffer, char c)
{
	size_t	i;
	
	i = 0;
	while(buffer[i] != c && buffer[i])
		i++;
	return(i);
}

char	*process_parked(char **parked)
{
	char	*line;

	if ((*parked)[0] == '\0')
	{
		free(*parked);
		*parked = NULL;
		return (NULL);
	}
	line = current_line(*parked);
	if (!line)
	{
		free(*parked);
		*parked = NULL;
		return (NULL);
	}
	*parked = leftover(*parked, line);
	if (!*parked)
	{
		free(line);
		return (NULL);
	}
	return (line);
}
