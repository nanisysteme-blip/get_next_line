/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 01:50:36 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/31 14:30:39 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_gnlclear(t_gnl **head, t_gnl *curr);

char	*ft_check(t_gnl **curr)
{
	char	*new_line;
	int		count;
	char	*post;
	char	*tmp;

	post = ft_strchr((*curr)->reste, '\n');
	if (!post)
		return (NULL);
	count = post - (*curr)->reste;
	new_line = malloc(count + 2);
	if (!new_line)
		return (NULL);
	new_line[count + 1] = '\0';
	new_line[count] = '\n';
	while (count-- > 0)
		new_line[count] = (*curr)->reste[count];
	tmp = (*curr)->reste;
	(*curr)->reste = ft_strjoin("", post + 1);
	free(tmp);
	return (new_line);
}

char	*ft_read(int fd, t_gnl **curr, t_gnl **head)
{
	ssize_t	n_read;
	char	*buff;
	char	*line;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	n_read = 1;
	while (n_read > 0 && !ft_strchr((*curr)->reste, '\n'))
	{
		n_read = read(fd, buff, BUFFER_SIZE);
		if (n_read < 0)
			return (free(buff), NULL);
		buff[n_read] = '\0';
		line = (*curr)->reste;
		(*curr)->reste = ft_strjoin((*curr)->reste, buff);
		free(line);
	}
	free(buff); // on met free buf ici , car cela est tres important , si buff est alloue ,  mais que on a pas pu lire n == 0
	line = ft_check(curr);
	if (!line && (*curr)->reste && *((*curr)->reste))
		line = ft_strjoin((*curr)->reste, "");
	if (!line || !ft_strchr(line, '\n'))
		return (ft_gnlclear(head, *curr), line);
	return (line);
}

t_gnl	*ft_initiate(int fd, t_gnl **head)
{
	t_gnl	*tmp;

	if (!head)
		return (NULL);
	if (!*head)
		*head = ft_gnlnew(-2);
	if (!*head)
		return (NULL);
	tmp = *head;
	while (tmp->next)
	{
		if (tmp->fd == fd)
			return (tmp);
		tmp = tmp->next;
	}
	if (tmp->fd == fd)
		return (tmp);
	tmp->next = ft_gnlnew(fd);
	return (tmp->next);
}

void	ft_gnlclear(t_gnl **head, t_gnl *curr)
{
	t_gnl	*tmp;

	if (!head || !curr || !*head || *head == curr)
		return ;
	tmp = *head;
	while (tmp->next && tmp->next != curr)
		tmp = tmp->next;
	if (!tmp->next)
		return ;
	tmp->next = curr->next;
	free(curr->reste);
	free(curr);
	if (!(*head)->next)
	{
		free((*head)->reste);
		free(*head);
		*head = NULL;
	}
}

char	*get_next_line(int fd)
{
	static t_gnl	*head;
	char			*line;
	t_gnl			*curr;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	curr = ft_initiate(fd, &head);
	if (!curr)
		return (NULL);
	line = ft_read(fd, &curr, &head);
	return (line);
}
