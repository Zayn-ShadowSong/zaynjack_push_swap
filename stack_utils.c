/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 06:37:37 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/10 12:11:58 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_ctx(t_ctx *c)
{
	int	i;

	c->a.top = NULL;
	c->a.bottom = NULL;
	c->a.size = 0;
	c->b.top = NULL;
	c->b.bottom = NULL;
	c->b.size = 0;
	c->disorder = 0.0;
	c->strategy_name = "Null";
	c->complexity = "Null";
	i = 0;
	while (i < OP_COUNT)
		c->ops[i++] = 0;
	c->total = 0;
}

int	stack_add_back(t_stack *s, int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->value = value;
	node->rank = 0;
	node->next = NULL;
	node->prev = s->bottom;
	if (s->bottom)
		s->bottom->next = node;
	else
		s->top = node;
	s->bottom = node;
	s->size++;
	return (1);
}

int	is_sorted(t_stack *s)
{
	t_node	*cur;

	if (!s || !s->top)
		return (1);
	cur = s->top;
	while (cur->next)
	{
		if (cur->value > cur->next->value)
			return (0);
		cur = cur->next;
	}
	return (1);
}

void	free_stack(t_stack *s)
{
	t_node	*cur;
	t_node	*next;

	cur = s->top;
	while (cur)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	s->top = NULL;
	s->bottom = NULL;
	s->size = 0;
}

void	free_ctx(t_ctx *c)
{
	free_stack(&c->a);
	free_stack(&c->b);
}
