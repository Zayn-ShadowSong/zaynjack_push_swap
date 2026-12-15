/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmin-nai <bmin-nai@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 04:45:01 by bmin-nai          #+#    #+#             */
/*   Updated: 2026/12/15 21:12:05 by bmin-nai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_duplicate(t_stack *s)
{
	t_node	*i;
	t_node	*j;

	i = s->top;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->value == j->value)
				return (1);
			j = j->next;
		}
		i = i->next;
	}
	return (0);
}

static int	is_space(char ch)
{
	return (ch == ' ' || (ch >= 9 && ch <= 13));
}

static void	add_token(t_ctx *c, const char *s, int len)
{
	char	*tok;
	int		i;
	int		value;

	tok = malloc(len + 1);
	if (!tok)
		exit_error(c);
	i = 0;
	while (i < len)
	{
		tok[i] = s[i];
		i++;
	}
	tok[i] = '\0';
	if (!ft_atoi_check(tok, &value) || !stack_add_back(&c->a, value))
	{
		free(tok);
		exit_error(c);
	}
	free(tok);
}

static void	parse_arg(t_ctx *c, const char *s)
{
	int	i;
	int	len;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && is_space(s[i]))
			i++;
		len = 0;
		while (s[i + len] && !is_space(s[i + len]))
			len++;
		if (len > 0)
		{
			add_token(c, s + i, len);
			count++;
		}
		i += len;
	}
	if (count == 0)
		exit_error(c);
}

void	parse_args(t_ctx *c, int argc, char **argv, int start)
{
	int	i;

	i = start;
	while (i < argc)
	{
		if (!is_flag(argv[i]))
			parse_arg(c, argv[i]);
		i++;
	}
	if (has_duplicate(&c->a))
		exit_error(c);
}
