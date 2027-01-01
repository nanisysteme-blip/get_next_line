#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "get_next_line.h"

static int	g_failures = 0;

static void	write_file(const char *path, const char *content, size_t len)
{
	int		fd;
	size_t	written;
	ssize_t	n;

	fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("open write");
		exit(1);
	}
	written = 0;
	while (written < len)
	{
		n = write(fd, content + written, len - written);
		if (n <= 0)
		{
			perror("write");
			close(fd);
			exit(1);
		}
		written += (size_t)n;
	}
	close(fd);
}

static void	check_line(const char *name, int idx, char *got, const char *exp)
{
	if (exp == NULL)
	{
		if (got != NULL)
		{
			printf("[KO] %s (ligne %d) : attendu NULL, recu \"%s\"\n",
				name, idx, got);
			g_failures++;
		}
		return ;
	}
	if (got == NULL || strcmp(got, exp) != 0)
	{
		printf("[KO] %s (ligne %d) :\n  attendu : \"%s\"\n  recu    : \"%s\"\n",
			name, idx, exp, got ? got : "(NULL)");
		g_failures++;
	}
}

static void	run_case(const char *name, const char *content,
		const char **expected, int count)
{
	const char	*path = ".gnl_tmp_test";
	int			fd;
	int			i;
	char		*line;

	write_file(path, content, strlen(content));
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		perror("open read");
		exit(1);
	}
	i = 0;
	while (i < count)
	{
		line = get_next_line(fd);
		check_line(name, i + 1, line, expected[i]);
		free(line);
		i++;
	}
	line = get_next_line(fd);
	check_line(name, count + 1, line, NULL);
	free(line);
	line = get_next_line(fd);
	check_line(name, count + 2, line, NULL);
	free(line);
	close(fd);
	unlink(path);
	printf("[DONE] %s\n", name);
}

static void	test_long_line(void)
{
	const char		*path = ".gnl_tmp_long";
	const size_t	big_len = 20000;
	char			*buf;
	char			*line;
	int				fd;

	buf = malloc(big_len + 2);
	if (!buf)
		exit(1);
	memset(buf, 'A', big_len);
	buf[big_len] = '\n';
	buf[big_len + 1] = '\0';
	write_file(path, buf, big_len + 1);
	fd = open(path, O_RDONLY);
	line = get_next_line(fd);
	if (!line || strlen(line) != big_len + 1 || strcmp(line, buf) != 0)
	{
		printf("[KO] longue ligne (20000 chars + \\n)\n");
		g_failures++;
	}
	free(line);
	line = get_next_line(fd);
	check_line("longue ligne EOF", 2, line, NULL);
	free(line);
	close(fd);
	unlink(path);
	free(buf);
	printf("[DONE] longue ligne (20000 chars)\n");
}

static void	test_invalid_fds(void)
{
	char	*line;
	int		fd;

	line = get_next_line(-1);
	check_line("fd = -1", 1, line, NULL);
	free(line);
	line = get_next_line(4242);
	check_line("fd non ouvert (4242)", 1, line, NULL);
	free(line);
	fd = open(".gnl_tmp_closed", O_CREAT | O_RDONLY, 0644);
	if (fd >= 0)
	{
		close(fd);
		line = get_next_line(fd);
		check_line("fd ferme", 1, line, NULL);
		free(line);
		unlink(".gnl_tmp_closed");
	}
	printf("[DONE] fd invalides\n");
}
static void	test_read_error_recovery(void)
{
	const char	*path = ".gnl_tmp_err";
	int			fd;
	char		*line;

	write_file(path, "debut\nreste\n", 12);
	fd = open(path, O_RDONLY);
	line = get_next_line(fd);
	check_line("reprise apres erreur (avant)", 1, line, "debut\n");
	free(line);
	close(fd);
	line = get_next_line(fd);
	if (BUFFER_SIZE >= 12)
	{
		check_line("ligne deja en stash", 2, line, "reste\n");
		free(line);
		line = get_next_line(fd);
	}
	check_line("reprise apres erreur (EBADF)", 3, line, NULL);
	free(line);
	fd = open(path, O_RDONLY);
	line = get_next_line(fd);
	check_line("reprise apres erreur (reouverture)", 1, line, "debut\n");
	free(line);
	while ((line = get_next_line(fd)) != NULL)
		free(line);
	close(fd);
	unlink(path);
	printf("[DONE] erreur read + reouverture\n");
}


int	main(void)
{
	const char	*exp_1char_nl[] = {"\n"};
	const char	*exp_1char[] = {"x"};
	const char	*exp_only_nl[] = {"\n", "\n", "\n", "\n"};
	const char	*exp_std[] = {"ligne 1\n", "ligne 2\n", "ligne 3\n"};
	const char	*exp_no_nl[] = {"ligne 1\n", "ligne 2\n", "sans retour"};
	const char	*exp_alternating[] = {"\n", "a\n", "\n", "b"};
	const char	*exp_sizes[] = {
		"123456789\n",
		"12345678901234567890123456789012345678901\n",
		"fin"
	};

	printf("=== Tests GNL (BUFFER_SIZE = %d) ===\n", BUFFER_SIZE);
	run_case("fichier vide", "", NULL, 0);
	run_case("1 seul \\n", "\n", exp_1char_nl, 1);
	run_case("1 seul caractere sans \\n", "x", exp_1char, 1);
	run_case("plusieurs \\n consecutifs", "\n\n\n\n", exp_only_nl, 4);
	run_case("lignes normales avec \\n final",
		"ligne 1\nligne 2\nligne 3\n", exp_std, 3);
	run_case("derniere ligne sans \\n",
		"ligne 1\nligne 2\nsans retour", exp_no_nl, 3);
	run_case("lignes vides et pleines alternees",
		"\na\n\nb", exp_alternating, 4);
	run_case("tailles autour de BUFFER_SIZE",
		"123456789\n12345678901234567890123456789012345678901\nfin",
		exp_sizes, 3);
	test_long_line();
	test_invalid_fds();
	test_read_error_recovery();
	if (g_failures == 0)
		printf("=== RESULTAT : TOUS LES TESTS SONT PASSES ===\n");
	else
		printf("=== RESULTAT : %d ECHEC(S) ===\n", g_failures);
	return (g_failures != 0);
}
