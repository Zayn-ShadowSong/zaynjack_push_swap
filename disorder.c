/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 04:27:51 by kythu             #+#    #+#             */
/*   Updated: 2026/12/10 04:44:48 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static long	count_mistakes(t_stack *s)
{
	t_node	*i;
	t_node	*j;
	long	mistakes;

	mistakes = 0;
	i = s->top;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->value > j->value)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	return (mistakes);
}

double	compute_disorder(t_stack *s)
{
	long	total_pairs;

	if (s->size < 2)
		return (0.0);
	total_pairs = (long)s->size * (s->size - 1) / 2;
	return ((double)count_mistakes(s) / total_pairs);
}
