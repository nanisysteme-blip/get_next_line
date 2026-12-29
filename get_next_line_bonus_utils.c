/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 16:09:35 by dtraore           #+#    #+#             */
/*   Updated: 2026/10/30 12:24:57 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(int fd)
{
	t_list	*n_node;

	n_node = malloc(sizeof(*n_node));
	if (!n_node)
		return (NULL);
	n_node -> fd = fd;
	n_node -> reste = ft_strdup("");
	if (!n_node -> reste)
	{
		free(n_node);
		return (NULL);
	}
	return (n_node);
}

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

t_list	*ft_lstlast(t_list *lst)
{
	t_list	*last;

	if (!lst)
		return (NULL);
	last = lst;
	while (last->next != NULL)
		last = last->next;
	return (last);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*last;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	last = ft_lstlast(*lst);
	last->next = new;
}

void	free_reste(char	*reste)
{
	free(reste);
}

void	ft_lstdelone(t_list *lst, void (*del)(char *))
{
	if (!lst || !del)
		return ;
	del(lst->reste);
	free(lst);
}

void	ft_lstclear(t_list **lst, void (*del)(char *))
{
	t_list	*next;

	if (!lst || !del)
		return ;
	next = NULL;
	while (*lst != NULL)
	{
		next = (*lst)->next;
		ft_lstdelone((*lst), del);
		*lst = next;
	}
	*lst = NULL;
}
