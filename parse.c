/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 04:45:01 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/12 11:23:46 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_duplicate(t_stack *s)
{
	t_node	*i;
	t_node	*j;

	i = s->top;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->value == j->value)
				return (1);
			j = j->next;
		}
		i = i->next;
	}
	return (0);
}

void	parse_args(t_ctx *c, int argc, char **argv, int start)
{
	int	i;
	int	value;

	i = start;
	while (i < argc)
	{
		if (!ft_atoi_check(argv[i], &value))
			exit_error(c);
		if (!stack_add_back(&c->a, value))
			exit_error(c);
		i++;
	}
	if (has_duplicate(&c->a))
		exit_error(c);
}
