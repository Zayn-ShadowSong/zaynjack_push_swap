/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:59:40 by kythu             #+#    #+#             */
/*   Updated: 2026/12/05 01:09:58 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"push_swap.h"

static void	swap(t_stack *s)
{
	t_node	*first;
	t_node	*second;

	if (s->size < 2)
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
	swap(&c->a);
	log_op(c, OP_SA, "sa");
}

void	sb(t_ctx *c)
{
	swap(&c->b);
	log_op(c, OP_SB, "sb");
}

void	ss(t_ctx *c)
{
	swap(&c->a);
	swap(&c->b);
	log_op(c, OP_SS, "ss");
}
