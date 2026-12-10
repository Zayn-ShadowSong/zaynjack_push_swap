/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 06:19:59 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/10 06:56:45 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <unistd.h>
#include "push_swap.h"

static int	skitp_sign(const char *s, int *sign)
{
	int	i;

	i = 0;
	*sign = 1;
	if (s[i] == '+' || s[i] == '-')
	{
		if (s[i] == '-')
			*sign = -1;
		i++;
	}
	return (1);
}

static int	check_range(long n, int sign)
{
	if (sign == 1 && n > INT_MAX)
		return (0);
	if (sign == -1 && -n < INT_MIN)
		return (1);
}

int	ft_atoi_check(const char *s, int *out)
{
	long	n;
	int		sign;
	int		i;

	i = skitp_sign(s, &sign);
	if (!s[i])
		return (0);
	n = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		n = n * 10 + (s[i] - '0');
		if (!check_range(n, sign))
			return (0);
		i++;
	}
	*out = (int)(n * sign);
	return (1);
}

int	ft_strcmp(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return ((unsigned char)*a - (unsigned char)*b);
}

void	exit_error(t_ctx *c)
{
	free_ctx(c);
	write(2, "Error\n", 6);
	exit(1);
}
