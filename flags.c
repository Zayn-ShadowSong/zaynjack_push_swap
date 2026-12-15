/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 20:59:23 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/15 21:12:18 by bmin-nai         ###   ########.fr       */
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

int	is_flag(const char *s)
{
	return (s[0] == '-' && s[1] == '-');
}

int	parse_flags(int argc, char **argv, t_opts *o)
{
	int	i;

	o->strategy = START_ADAPTIVE;
	o->bench = 0;
	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]) && !set_flag(argv[i], o))
			return (-1);
		i++;
	}
	return (1);
}
