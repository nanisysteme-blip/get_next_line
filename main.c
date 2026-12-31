#include "get_next_line_bonus.h"
#include <stdio.h>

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

static void	setup_files(const char **names)
{
	create_file(names[0], "F1 - ligne 1\nF1 - ligne 2\nF1 - ligne 3 sans nl");
	create_file(names[1], "F2 - seule ligne\n");
	create_file(names[2], "");
	create_file(names[3], "\n\nF4 - apres deux lignes vides\n");
	create_file(names[4],
		"F5 - ligne tres longue pour tester plusieurs tours de BUFFER_SIZE"
		" avec read() et ft_strjoin()\nF5 - derniere ligne");
}

int	main(void)
{
	const char	*names[5] = {
		"test1.txt", "test2.txt", "test3.txt", "test4.txt", "test5.txt"
	};
	int			fds[5];
	int			active;
	int			i;
	char		*line;

	setup_files(names);
	i = -1;
	while (++i < 5)
		fds[i] = open(names[i], O_RDONLY);
	active = 1;
	while (active)
	{
		active = 0;
		i = -1;
		while (++i < 5)
		{
			if (fds[i] < 0)
				continue ;
			line = get_next_line(fds[i]);
			if (line)
			{
				printf("[fd=%d | %s] %s", fds[i], names[i], line);
				if (!ft_strchr(line, '\n'))
					printf("  <-- (sans \\n)\n");
				free(line);
				active = 1;
			}
			else
			{
				close(fds[i]);
				fds[i] = -1;
			}
		}
	}
	return (0);
}

