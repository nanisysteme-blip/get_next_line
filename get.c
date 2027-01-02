/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 15:45:39 by dtraore           #+#    #+#             */
/*   Updated: 2027/01/01 17:14:36 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_last_mov(char **strash, char *line)
{
	if (!strash || !*strash)
		return (NULL);
	if (!line)
	{
		line = ft_strjoin(*strash, "");
		free(*strash);
		*strash = NULL;
		if (!line || !*line)
		{
			free(line);
			return (NULL);
		}
	}
	return (line);
}

char	*ft_check(char **strash)
{
	int	count;
	char	*new_line;
	char	*tmp;
	char	*pos;

	pos = ft_strchr(*strash, '\n');
	if (!pos)
		return (NULL);
	count = pos - (*strash);
	new_line = malloc(count + 2);
	if (!new_line)
		return (NULL);
	new_line[count + 1] = '\0';
	new_line[count] = '\n';
	while (count-- > 0)
		new_line[count] = (*strash)[count];
	tmp = *strash;
	*strash = ft_strjoin(pos + 1, "");
	if (!*strash)
		return (free(new_line), (NULL));
	free(tmp);
	return (new_line);
}

char	*ft_read(int fd, char **strash)
{
	char	*buff;
	char	*line;
	ssize_t	n_read;

	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	n_read = 1;
	while (n_read > 0 && !ft_strchr(*strash, '\n'))
	{
		n_read = read(fd, buff, BUFFER_SIZE);
		if (n_read < 0)
		{
			free(*strash);
			*strash = NULL;
			return (free(buff), NULL);
		}
		buff[n_read] = '\0';
		line = *strash;
		*strash = ft_strjoin(*strash, buff);
		if (!*strash)
			return (free(buff), NULL);
		free(line);
	}
	free(buff);
	line = ft_check(strash);
	return (ft_last_mov(strash , line));
}

char	*get_next_line(int fd)
{
	static char *strash;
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
	return (line);
}
