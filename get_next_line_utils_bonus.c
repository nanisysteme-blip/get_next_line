/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:38:40 by dtraore           #+#    #+#             */
/*   Updated: 2027/01/01 19:36:47 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

t_gnl	*ft_gnlnew(int fd)
{
	t_gnl	*new;

	new = malloc(sizeof(*new));
	if (!new)
		return (NULL);
	new->fd = fd;
	new->reste = ft_strjoin("", "");
	if (!new->reste)
	{
		free(new);
		return (NULL);
	}
	new->next = NULL;
	return (new);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	int		i;
	int		j;
	char	*ret;

	if (!s1 || !s2)
		return (NULL);
	ret = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!ret)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		ret[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		ret[i + j] = s2[j];
		j++;
	}
	ret[i + j] = '\0';
	return (ret);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)(s + i));
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)(s + i));
	return (NULL);
}

char	*last_mov(
{
	if (!line && (*curr)->reste && *((*curr)->reste))
		line = ft_strjoin((*curr)->reste, "");
	if (!line || !ft_strchr(line, '\n'))
		return (ft_gnlclear(head, *curr), line);
	return (line);
}
