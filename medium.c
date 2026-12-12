/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:25:11 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/09 19:25:11 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunk(t_ctx *c, int start, int end, int count)
{
	int	pushed;

	pushed = 0;
	while (pushed < count)
	{
		if (c->a.top->rank >= start
			&& c->a.top->rank <= end)
		{
			pb(c);
			pushed++;
		}
		else
			ra(c);
	}
}

static int	find_max_pos(t_stack *s)
{
	t_node	*current;
	int		max;
	int		pos;
	int		max_pos;

	current = s->top;
	max = current->rank;
	pos = 0;
	max_pos = 0;
	while (current)
	{
		if (current->rank > max)
		{
			max = current->rank;
			max_pos = pos;
		}
		current = current->next;
		pos++;
	}
	return (max_pos);
}


static void	push_all_back(t_ctx *c)
{
	int	pos;

	while (c->b.size > 0)
	{
		pos = find_max_pos(&c->b);
		if (pos <= c->b.size / 2)
		{
			while (pos-- > 0)
				rb(c);
		}
		else
		{
			pos = c->b.size - pos;
			while (pos-- > 0)
				rrb(c);
		}
		pa(c);
	}
}

void	chunk_sort(t_ctx *c)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;

	if (!c || c->a.size < 2 || is_sorted(&c->a))
		return ;
	size = c->a.size;
	chunk_size = 1;
	while (chunk_size * chunk_size < size)
		chunk_size++;
	start = 0;
	while (start < size)
	{
		end = start + chunk_size - 1;
		if (end >= size)
			end = size - 1;
		push_chunk(c, start, end, end - start + 1);
		start = end + 1;
	}
	push_all_back(c);
}