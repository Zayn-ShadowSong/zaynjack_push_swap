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

static int	find_max_pos(t_stack *s, int count)
{
	t_node	*current;
	int		max;
	int		pos;
	int		max_pos;

	current = s->top;
	max = current->rank;
	pos = 0;
	max_pos = 0;
	while (pos < count)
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

static void	move_max_to_a(t_ctx *c, int count)
{
	int	pos;
	int	i;

	pos = find_max_pos(&c->b, count);
	i = 0;
	while (i < pos)
	{
		rb(c);
		i++;
	}
	pa(c);
	i = 0;
	while (i < pos)
	{
		rrb(c);
		i++;
	}
}

static void	sort_chunk(t_ctx *c, int count)
{
	while (count > 0)
	{
		move_max_to_a(c, count);
		count--;
	}
}

void	chunk_sort(t_ctx *c)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;
	int	count;

	if (!c || c->a.size < 2)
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
		count = end - start + 1;
		push_chunk(c, start, end, count);
		start = end + 1;
	}
	end = size - 1;
	while (end >= 0)
	{
		start = end - chunk_size + 1;
		if (start < 0)
			start = 0;
		count = end - start + 1;
		sort_chunk(c, count);
		end = start - 1;
	}
}

