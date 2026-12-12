/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:48:31 by kythu             #+#    #+#             */
/*   Updated: 2026/12/12 05:39:04 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	pos_of_rank(t_stack *s, int rank)
{
	t_node	*cur;
	int		pos;

	cur = s->top;
	pos = 0;
	while (cur && cur->rank != rank)
	{
		cur = cur->next;
		pos++;
	}
	return (pos);
}

static void	rotate_to_top(t_ctx *c, int rank)
{
	int	pos;

	pos = pos_of_rank(&c->a, rank);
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

static void	sort_three(t_ctx *c)
{
	int	x;
	int	y;
	int	z;

	x = c->a.top->rank;
	y = c->a.top->next->rank;
	z = c->a.bottom->rank;
	if (x > y && y < z && x < z)
		sa(c);
	else if (x > y && y > z)
	{
		sa(c);
		rra(c);
	}
	else if (x > y && y < z && x > z)
		ra(c);
	else if (x < y && y > z && x < z)
	{
		sa(c);
		ra(c);
	}
	else if (x < y && y > z && x > z)
		rra(c);
}

void	sort_small(t_ctx *c)
{
	int	target;

	if (!c || c->a.size < 2 || is_sorted(&c->a))
		return ;
	if (c->a.size == 2)
	{
		sa(c);
		return ;
	}
	target = 0;
	while (c->a.size > 3)
	{
		rotate_to_top(c, target++);
		pb(c);
	}
	sort_three(c);
	while (c->b.size > 0)
		pa(c);
}
