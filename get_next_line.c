/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 21:00:04 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/31 16:07:22 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_check(char **strash)
{
	char	*new_line;
	int		count;
	char	*pos;
	char	*tmp;

	pos = ft_strchr(*strash, '\n');
	if (!pos)
		return (NULL);	//// 0   1  2    3   4  5  6  7        
	count = pos - (*strash); /// [a][b][c]['\n'][d][o][u][p] -> count = 3 - 0 = 3 + 1('\n') + 1('\0')
	new_line = malloc(sizeof(count + 2));
	if (!new_line)
		return (NULL);
	new_line[count] = '\n';
	new_line[count + 1] = '\0';
	while (count-- > 0)
		new_line[count] = (*strash)[count];
	tmp = (*strash);
	(*strash) = ft_strjoin(pos + 1, "");
	free(tmp);
	return (new_line);
}

char	*ft_read(int fd, char **strash)
{
	ssize_t	n_read;
	char	*buff;
	char	*line;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	n_read = 1;
	while (n_read > 0 && !ft_strchr(*strash, '\n'))
	{
		n_read = read(fd, buff, BUFFER_SIZE);
		if (n_read < 0)
			return (free(buff), NULL);
		buff[n_read] = '\0';
		line = (*strash);
 		(*strash) = ft_strjoin(*strash, buff);
		free(line);
	}
	free(buff);
	line = ft_check(strash);
	if (!line && (*strash) && *(*strash))
		line = ft_strjoin((*strash), "");
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*strash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!strash)
	{
		strash = ft_strjoin("", "");
		if (!strash)
			return (NULL);
	}
	line = ft_read(fd, &strash);
	if ((!line && strash) || !*(strash))
	{
		free(strash);
		strash = NULL;
	}
	return (line);
}
