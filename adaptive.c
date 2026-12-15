/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 06:17:12 by kythu             #+#    #+#             */
/*   Updated: 2026/12/15 21:08:17 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	pick_label(t_ctx *c)
{
	c->strategy_name = "Adaptive";
	if (c->disorder < 0.2)
		c->complexity = "O(n^2)";
	else if (c->disorder < 0.5)
		c->complexity = "O(n\xe2\x88\x9a" "n)";
	else
		c->complexity = "O(n log n)";
}

void	sort_adaptive(t_ctx *c)
{
	pick_label(c);
	if (is_sorted(&c->a))
		return ;
	if (c->a.size <= 5)
		sort_small(c);
	else if (c->disorder < 0.2)
		simple_sort(c);
	else if (c->disorder < 0.5)
		chunk_sort(c);
	else
		sort_radix(c);
}
