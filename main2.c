/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 14:59:17 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/31 16:11:28 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "get_next_line.h" 

static void	create_file(const char *name, const char *content)
{
	int		fd;
	ssize_t	len;

	fd = open(name, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return ;
	len = 0;
	while (content[len])
		len++;
	write(fd, content, len);
	close(fd);
}

int	main(void)
{
	char	*ret;
	int	i;
	char	*name = "nani.txt";

	create_file(name, "sdfdsfasf\nsffsg\nfsg\nga");
	int fd = open(name, O_RDONLY);
	i = 1;
	ret = get_next_line(fd);
	while (ret)
	{
		printf("%d-l) %s", i, ret);
		free(ret);
		ret = get_next_line(fd);
	}
	if(ret)
		free(ret);
	return (0);
}
