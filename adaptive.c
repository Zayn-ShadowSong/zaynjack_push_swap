/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 06:17:12 by kythu             #+#    #+#             */
/*   Updated: 2026/12/12 11:28:04 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_ctx *c)
{
	c->strategy_name = "Adaptive";
	if (c->a.size <= 5)
		sort_small(c);
	else if (c->disorder < 0.2)
	{
		c->complexity = "O(n^2)";
		simple_sort(c);
	}
	else if (c->disorder < 0.5)
	{
		c->complexity = "O(n\xe2\x88\x9a" "n)";
		chunk_sort(c);
	}
	else
	{
		c->complexity = "O(n log n)";
		sort_radix(c);
	}
}
