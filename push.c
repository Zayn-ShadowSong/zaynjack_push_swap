/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:24:12 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/09 19:24:12 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	node->prev = NULL;
	return (node);
}

static void	attach_top(t_stack *s, t_node *node)
{
	node->prev = NULL;
	node->next = s->top;
	if (s->top)
		s->top->prev = node;
	else
		s->bottom = node;
	s->top = node;
	s->size++;
}

static void	push(t_stack *src, t_stack *dst)
{
	t_node	*node;

	if (!src || !dst || src->size == 0)
		return ;
	node = detach_top(src);
	attach_top(dst, node);
}

void	pa(t_ctx *c)
{
	if (!c || c->b.size == 0)
		return ;
	push(&c->b, &c->a);
	log_op(c, OP_PA, "pa");
}

void	pb(t_ctx *c)
{
	if (!c || c->a.size == 0)
		return ;
	push(&c->a, &c->b);
	log_op(c, OP_PB, "pb");
}



// static t_node	*detach_top(t_stack *s)
// {
// 	t_node	*node;

// 	node = s->top;
// 	s->top = node->next;
// 	if (s->top)
// 		s->top->prev = NULL;
// 	else
// 		s->bottom = NULL;
// 	s->size--;
// 	node->next = NULL;
// 	return (node);
// }

// static t_node	*attach_top(t_stack *s, t_node *node)
// {
// 	node->prev = NULL;
// 	node->next = s->top;
// 	if (s->top)
// 		s->top->prev = node;
// 	else
// 		s->bottom = node;
// 	s->top =node;
// 	s->size++;
// }

// static void push (t_stack *src, t_stack *dst)
// {
// 	if (src->size == 0)
// 		return ;
// 	attach_top(dst, detach_top(src));
// }

// void	pa(t_ctx *c)
// {
// 	push(&c->b, &c->a);
// 	log_op(c, OP_PA, "pa");
// }

// void	pb(t_ctx *c)
// {
// 	push(&c->a, &c->b);
// 	log_op(c, OP_PB, "pb");
// }
