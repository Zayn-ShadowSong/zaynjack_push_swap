/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:31:37 by kythu             #+#    #+#             */
/*   Updated: 2026/12/05 00:25:34 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void rotate(t_stack *s)
{
	t_node	*old_top;

	if (s->size < 2)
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
	rotate(&c->a);
	log_op(c, OP_RA, "ra");
}

void	rb(t_ctx *c)
{
	rotate(&c->b);
	log_op(c, OP_RB, "rb");
}

void	rr(t_ctx *c)
{
	rotate(&c->a);
	rotate(&c->b);
	log_op(c, OP_RR, "rr");
}
