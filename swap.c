/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:24:29 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/09 19:24:29 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack *s)
{
	t_node	*first;
	t_node	*second;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	else
		s->bottom = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	s->top = second;
}

void	sa(t_ctx *c)
{
	if (!c || c->a.size < 2)
		return ;
	swap(&c->a);
	log_op(c, OP_SA, "sa");
}

void	sb(t_ctx *c)
{
	if (!c || c->b.size < 2)
		return ;
	swap(&c->b);
	log_op(c, OP_SB, "sb");
}

void	ss(t_ctx *c)
{
	int	changed;

	if (!c)
		return ;
	changed = 0;
	if (c->a.size >= 2)
	{
		swap(&c->a);
		changed = 1;
	}
	if (c->b.size >= 2)
	{
		swap(&c->b);
		changed = 1;
	}
	if (changed)
		log_op(c, OP_SS, "ss");
}

// static void	swap(t_stack *s)
// {
// 	t_node	*first;
// 	t_node	*second;

// 	if (s->size < 2)
// 		return ;
// 	first = s->top;
// 	second = first->next;
// 	first->next = second->next;
// 	if (second->next)
// 		second->next->prev = first;
// 	else
// 		s->bottom = first;
// 	second->prev = NULL;
// 	second->next = first;
// 	first->prev = second;
// 	s->top = second;
// }

// void	sa(t_ctx *c)
// {
// 	swap(&c->a);
// 	log_op(c, OP_SA, "sa");
// }

// void	sb(t_ctx *c)
// {
// 	swap(&c->b);
// 	log_op(c, OP_SB, "sb");
// }

// void	ss(t_ctx *c)
// {
// 	swap(&c->a);
// 	swap(&c->b);
// 	log_op(c, OP_SS, "ss");
// }
