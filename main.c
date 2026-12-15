/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 03:46:21 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/15 21:07:14 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_ctx	c;
	t_opts	o;

	if (argc < 2)
		return (0);
	init_ctx(&c);
	if (parse_flags(argc, argv, &o) < 0)
		exit_error(&c);
	parse_args(&c, argc, argv, 1);
	if (c.a.size == 0)
		return (0);
	assign_ranks(&c.a);
	c.disorder = compute_disorder(&c.a);
	run_strategy(&c, &o);
	if (o.bench)
		print_bench(&c);
	free_ctx(&c);
	return (0);
}
