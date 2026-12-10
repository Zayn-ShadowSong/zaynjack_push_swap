/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:53:19 by kythu             #+#    #+#             */
/*   Updated: 2026/12/10 11:13:57 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_ops(t_ctx *c, int start, int end)
{
	int	i;

	put_str(2, "[bench]");
	i = start;
	while (i < end)
	{
		put_str(2, " ");
		put_str(2, op_name(i));
		put_str(2, ": ");
		put_nbr(2, c->ops[i]);
		i++;
	}
	put_str(2, "\n");
}

void	print_bench(t_ctx *c)
{
	put_str(2, "[bench] disorder: ");
	put_percent(2, c->disorder);
	put_str(2, "\n[bench] strategy: ");
	put_str(2, c->strategy_name);
	put_str(2, " / ");
	put_str(2, c->complexity);
	put_str(2, "\n[bench] total_ops: ");
	put_nbr(2, c->total);
	put_str(2, "\n");
	print_ops(c, OP_SA, OP_RA);
	print_ops(c, OP_RA, OP_COUNT);
}
