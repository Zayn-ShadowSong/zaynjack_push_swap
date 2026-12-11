/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:30:08 by kythu             #+#    #+#             */
/*   Updated: 2026/12/11 17:33:35 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*op_name(t_op op)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr",};

	return (names[op]);
}

void	put_str(int fd, const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(fd, s, len);
}

void	put_nbr(int fd, long n)
{
	char	digit;

	if (n >= 10)
		put_nbr(fd, n / 10);
	digit = '0' + n % 10;
	write(fd, &digit, 1);
}

void	put_percent(int fd, double d)
{
	long	x;

	x = (long)(d * 10000 +0.5);
	put_nbr(fd, x / 100);
	put_str(fd, ".");
	if (x % 100 < 10)
		put_str (fd, "0");
	put_nbr(fd, x % 100);
	put_str(fd, "%");
}
