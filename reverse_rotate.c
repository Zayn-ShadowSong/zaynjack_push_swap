/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:25:50 by kythu             #+#    #+#             */
/*   Updated: 2026/12/05 00:38:37 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"push_swap.h"

static void	rev_rotate(t_stack *s)
{
	t_node *old_bottom;

	if (s->size < 2)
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
	rev_rotate(&c->a);
	log_op(c, OP_RRA, "rra");
}

void	rrb(t_ctx *c)
{
	rev_rotate(&c->b);
	log_op(c, OP_RRB, "rrb");
}

void	rrr(t_ctx *c)
{
	rev_rotate(&c->a);
	rev_rotate(&c->b);
	log_op(c, OP_RRR, "rrr");
}
