/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:16:04 by kythu             #+#    #+#             */
/*   Updated: 2026/12/11 17:27:14 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	set_info(t_ctx *c, const char *name, const char *cx)
{
	c->strategy_name = name;
	c->complexity = cx;
}

void	run_strategy(t_ctx *c, t_opts *o)
{
	if (o->strategy == START_SIMPLE)
	{
		set_info(c, "simple", "O(n^2)");
		simple_sort(c);
	}
	else if (o->strategy == START_MEDIUM)
	{
		set_info(c, "Medium", "O(n\xe2\x88\x9a" "n)");
		chunk_sort(c);
	}
	else if (o->strategy == START_COMPLEX)
	{
		set_info(c, "Complex", "O(n log n)");
		sort_radix(c);
	}
	else
		sort_adaptive(c);
}
