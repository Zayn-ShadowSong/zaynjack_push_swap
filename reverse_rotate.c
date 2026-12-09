/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:34:37 by kythu             #+#    #+#             */
/*   Updated: 2026/12/09 19:34:37 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rev_rotate(t_stack *s)
{
	t_node	*old_bottom;

	if (!s || s->size < 2)
		return ;
	old_bottom = s->bottom;
	s->bottom = old_bottom->prev;
	s->bottom->next = NULL;
	s->top->prev = old_bottom;
	old_bottom->next = s->top;
	old_bottom->prev = NULL;
	s->top = old_bottom;
}

void	rra(t_ctx *c)
{
	if (!c || c->a.size < 2)
		return ;
	rev_rotate(&c->a);
	log_op(c, OP_RRA, "rra");
}

void	rrb(t_ctx *c)
{
	if (!c || c->b.size < 2)
		return ;
	rev_rotate(&c->b);
	log_op(c, OP_RRB, "rrb");
}

void	rrr(t_ctx *c)
{
	int	changed;

	if (!c)
		return ;
	changed = 0;
	if (c->a.size >= 2)
	{
		rev_rotate(&c->a);
		changed = 1;
	}
	if (c->b.size >= 2)
	{
		rev_rotate(&c->b);
		changed = 1;
	}
	if (changed)
		log_op(c, OP_RRR, "rrr");
}

// static void	rev_rotate(t_stack *s)
// {
// 	t_node *old_bottom;

// 	if (s->size < 2)
// 		return ;
// 	old_bottom = s->bottom;
// 	s->bottom = old_bottom->prev;
// 	s->bottom->next = NULL;
// 	s->top->prev = old_bottom;
// 	old_bottom->next = s->top;
// 	old_bottom->prev = NULL;
// 	s->top = old_bottom;
// }

// void	rra(t_ctx *c)
// {
// 	rev_rotate(&c->a);
// 	log_op(c, OP_RRA, "rra");
// }

// void	rrb(t_ctx *c)
// {
// 	rev_rotate(&c->b);
// 	log_op(c, OP_RRB, "rrb");
// }

// void	rrr(t_ctx *c)
// {
// 	rev_rotate(&c->a);
// 	rev_rotate(&c->b);
// 	log_op(c, OP_RRR, "rrr");
// }