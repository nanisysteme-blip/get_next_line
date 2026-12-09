
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 02:49:46 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/09 11:00:00 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	apply_a(t_state *state, char *op)
{
	if (!ft_strncmp(op, "pa", 3))
		push_a(state);
	else if (!ft_strncmp(op, "pb", 3))
		push_b(state);
	else if (!ft_strncmp(op, "sa", 3))
		swap_a(state);
	else if (!ft_strncmp(op, "sb", 3))
		swap_b(state);
	else if (!ft_strncmp(op, "ss", 3))
		swap_both(state);
	else if (!ft_strncmp(op, "ra", 3))
		rotate_a(state);
	else
		return (0);
	return (1);
}

static int	apply_b(t_state *state, char *op)
{
	if (!ft_strncmp(op, "rb", 3))
		rotate_b(state);
	else if (!ft_strncmp(op, "rr", 3))
		rotate_both(state);
	else if (!ft_strncmp(op, "rra", 4))
		reverse_rotate_a(state);
	else if (!ft_strncmp(op, "rrb", 4))
		reverse_rotate_b(state);
	else if (!ft_strncmp(op, "rrr", 4))
		reverse_rotate_both(state);
	else
		return (0);
	return (1);
}

int	apply_instruction(t_state *state, char *r_op)
{
	return (apply_a(state, r_op) || apply_b(state, r_op));
}

static int	exec_instruction(t_state *state, char *s)
{
	size_t	len;

	len = ft_strlen(s);
	if (len == 0 || s[len - 1] != '\n')
		return (0);
	s[len - 1] = '\0';
	return (apply_instruction(state, s));
}

static int	run_instruction(t_state *state)
{
	char	*r_op;
	int		valide;

	r_op = get_next_line(0);
	valide = 1;
	while (r_op)
	{
		if (!valide || !exec_instruction(state, r_op))
			valide = 0;
		free(r_op);
		r_op = get_next_line(0);
	}
	return (valide);
}

int	main(int argc, char **argv)
{
	t_state	*state;
	int		valide;

	if (argc == 1)
		return (0);
	state = initiate_state(argc, argv);
	if (!state)
		exit_error(NULL);
	valide = run_instruction(state);
	if (!valide)
		exit_error(state);
	if (is_really_sorted(state))
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	full_clean(state);
	return (0);
}
