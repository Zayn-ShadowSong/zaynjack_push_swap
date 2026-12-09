/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 03:46:21 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/10 04:44:27 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	set_flag(const char *arg, t_opts *o)
{
	if (!ft_strcmp(arg, "--simple"))
		o->strategy = START_SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		o->strategy = START_MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		o->strategy = START_COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		o->strategy = START_ADAPTIVE;
	else if (!ft_strcmp(arg, "--bench"))
		o->bench = 1;
	else
		return (0);
	return (1);
}

static int	parse_flags(int argc, char **argv, t_opts *o)
{
	int	i;

	o->strategy = START_ADAPTIVE;
	o->bench = 0;
	o->name = "Null";
	o->complexity = "Null";
	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		if (!set_flag(argv[i], o))
			return (-1);
		i++;
	}
	o->start = i;
	return (1);
}

int	main(int argc, char **argv)
{
	t_ctx	c;
	t_opts	o;
	double	disorder;

	if (argc < 2)
		return (0);
	init_ctx(&c);
	if (parse_flags(argc, argv, &o) < 0)
		exit_error(&c);
	if (o.start >= argc)
		return (0);
	parse_args(&c, argc, argv, o.start);
	assign_ranks(&c.a);
	disorder = compute_disorder(&c.a);
	run_strategy(&c, &o, disorder);
	if (o.bench)
		print_bench(&c, &o, disorder);
	free_ctx(&c);
	return (0);
}
