/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_radix.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:52:11 by kythu             #+#    #+#             */
/*   Updated: 2026/12/09 22:24:26 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_bits(int size)
{
	int	bits;

	bits = 0;
	while (((size - 1) >> bits) != 0)
		bits++;
	return (bits);
}

static void	radix_pass(t_ctx *c, int bit, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (((c->a.top->rank >> bit) & 1) == 1)
			ra(c);
		else
			pb(c);
		i++;
	}
	while (c->b.size > 0)
		pa(c);
}

void	sort_radix(t_ctx *c)
{
	int	bits;
	int	bit;
	int	size;

	size = c->a.size;
	bits = max_bits(size);
	bit = 0;
	while (bit < bits && !is_sorted(&c->a))
	{
		radix_pass(c, bit, size);
		bit++;
	}
}
