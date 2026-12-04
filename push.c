/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 01:13:36 by kythu             #+#    #+#             */
/*   Updated: 2026/12/05 06:27:26 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"push_swap.h"

static t_node	*detach_top(t_stack *s)
{
	t_node	*node;

	node = s->top;
	s->top = node->next;
	if (s->top)
		s->top->prev = NULL;
	else
		s->bottom = NULL;
	s->size--;
	node->next = NULL;
	return (node);
}

static t_node	*attach_top(t_stack *s, t_node *node)
{
	node->prev = NULL;
	node->next = s->top;
	if (s->top)
		s->top->prev = node;
	else
		s->bottom = node;
	s->top =node;
	s->size++;
}

static void push (t_stack *src, t_stack *dst)
{
	if (src->size == 0)
		return ;
	attach_top(dst, detach_top(src));
}

void	pa(t_ctx *c)
{
	push(&c->b, &c->a);
	log_op(c, OP_PA, "pa");
}

void	pb(t_ctx *c)
{
	push(&c->a, &c->b);
	log_op(c, OP_PB, "pb");
}
