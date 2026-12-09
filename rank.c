/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 06:48:38 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/10 06:52:53 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_smaller(t_stack *s, int value)
{
	t_node	*cur;
	int		count;

	count = 0;
	cur = s->top;
	while (cur)
	{
		if (cur->value < value)
			count++;
		cur = cur->next;
	}
	return (count);
}

void	assign_ranks(t_stack *s)
{
	t_node	*cur;

	cur = s->top;
	while (cur)
	{
		cur->rank = count_smaller(s, cur->value);
		cur = cur->next;
	}
}