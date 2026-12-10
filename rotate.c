/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:25:18 by kythu             #+#    #+#             */
/*   Updated: 2026/12/09 22:25:18 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack *s)
{
	t_node	*old_top;

	if (!s || s->size < 2)
		return ;
	old_top = s->top;
	s->top = old_top->next;
	s->top->prev = NULL;
	s->bottom->next = old_top;
	old_top->prev = s->bottom;
	old_top->next = NULL;
	s->bottom = old_top;
}

void	ra(t_ctx *c)
{
	if (!c || c->a.size < 2)
		return ;
	rotate(&c->a);
	log_op(c, OP_RA, "ra");
}

void	rb(t_ctx *c)
{
	if (!c || c->b.size < 2)
		return ;
	rotate(&c->b);
	log_op(c, OP_RB, "rb");
}

void	rr(t_ctx *c)
{
	int	changed;

	if (!c)
		return ;
	changed = 0;
	if (c->a.size >= 2)
	{
		rotate(&c->a);
		changed = 1;
	}
	if (c->b.size >= 2)
	{
		rotate(&c->b);
		changed = 1;
	}
	if (changed)
		log_op(c, OP_RR, "rr");
}

// static void rotate(t_stack *s)
// {
// 	t_node	*old_top;

// 	if (s->size < 2)
// 		return ;
// 	old_top = s->top;
// 	s->top = old_top->next;
// 	s->top->prev = NULL;
// 	s->bottom->next = old_top;
// 	old_top->prev = s->bottom;
// 	old_top->next = NULL;
// 	s->bottom = old_top;
// }

// void	ra(t_ctx *c)
// {
// 	rotate(&c->a);
// 	log_op(c, OP_RA, "ra");
// }

// void	rb(t_ctx *c)
// {
// 	rotate(&c->b);
// 	log_op(c, OP_RB, "rb");
// }

// void	rr(t_ctx *c)
// {
// 	rotate(&c->a);
// 	rotate(&c->b);
// 	log_op(c, OP_RR, "rr");
// }