/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:32:26 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/09 17:32:36 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *s)
{
	t_node	*current;
	int		min;
	int		pos;
	int		min_pos;

	current = s->top;
	min = current->value;
	pos = 0;
	min_pos = 0;
	while (current)
	{
		if (current->value < min)
		{
			min = current->value;
			min_pos = pos;
		}
		current = current->next;
		pos++;
	}
	return (min_pos);
}

static void	bring_min_top(t_ctx *c)
{
	int	pos;

	pos = find_min_pos(&c->a);
	if (pos <= c->a.size / 2)
	{
		while (pos-- > 0)
			ra(c);
	}
	else
	{
		pos = c->a.size - pos;
		while (pos-- > 0)
			rra(c);
	}
}

void	simple_sort(t_ctx *c)
{
	if (!c || c->a.size < 2 || is_sorted(&c->a))
		return ;
	while (c->a.size > 1)
	{
		bring_min_top(c);
		pb(c);
	}
	while (c->b.size > 0)
		pa(c);
}
