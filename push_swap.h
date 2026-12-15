/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kythu <kythu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:33:23 by kythu             #+#    #+#             */
/*   Updated: 2026/12/09 19:33:23 by kythu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

typedef struct s_ctx
{
	t_stack		a;
	t_stack		b;
	int			ops[OP_COUNT];
	int			total;
	double		disorder;
	const char	*strategy_name;
	const char	*complexity;
}	t_ctx;

typedef enum e_strategy
{
	START_ADAPTIVE,
	START_SIMPLE,
	START_MEDIUM,
	START_COMPLEX
}	t_strategy;

typedef struct s_opts
{
	t_strategy	strategy;
	int			bench;
	int			start;
	const char	*name;
	const char	*complexity;
}	t_opts;

// parse.c
void		parse_args(t_ctx *c, int argc, char **argv, int start);
int			has_duplicate(t_stack *s);

// parse_utiles.c
int			ft_atoi_check(const char *str, int *out);
int			ft_strcmp(const char *a, const char *b);
void		exit_error(t_ctx *c);

// stack_utiles.c
void		init_ctx(t_ctx *c);
int			stack_add_back(t_stack *s, int value);
int			is_sorted(t_stack *s);
void		free_stack(t_stack *s);
void		free_ctx(t_ctx *c);

// rank.c
void		assign_ranks(t_stack *s);

// output.c
void		log_op(t_ctx *c, t_op op, const char *name);
const char	*op_name(t_op op);
void		put_str(int fd, const char *s);
void		put_nbr(int fd, long n);
void		put_percent(int fd, double d);
void		print_bench(t_ctx *c);

// operations
void		sa(t_ctx *c);
void		sb(t_ctx *c);
void		ss(t_ctx *c);

void		pa(t_ctx *c);
void		pb(t_ctx *c);

void		ra(t_ctx *c);
void		rb(t_ctx *c);
void		rr(t_ctx *c);

void		rra(t_ctx *c);
void		rrb(t_ctx *c);
void		rrr(t_ctx *c);

void		simple_sort(t_ctx *c);
void		chunk_sort(t_ctx *c);
double		compute_disorder(t_stack *s);
void		sort_adaptive(t_ctx *c);
void		sort_radix(t_ctx *c);
void		sort_small(t_ctx *c);
void		run_strategy(t_ctx *c, t_opts *o);

int			parse_flags(int argc, char **argv, t_opts *o);
int			is_flag(const char *s);
#endif

// #ifndef PUSH_SWAP_H
// # define PUSH_SWAP_H

// #include <stdlib.h>

// typedef enum e_op
// {
// 	OP_SA,
// 	OP_SB,
// 	OP_SS,
// 	OP_PA,
// 	OP_PB,
// 	OP_RA,
// 	OP_RB,
// 	OP_RR,
// 	OP_RRA,
// 	OP_RRB,
// 	OP_RRR,
// 	OP_COUNT
// }	t_op;

// typedef struct s_node
// {
// 	int				value;
// 	int				rank;
// 	struct s_node	*next;
// 	struct s_node	*prev;
// }	t_node;

// typedef struct s_stack
// {
// 	t_node	*top;
// 	t_node	*bottom;
// 	int		size;
// }	t_stack;

// typedef struct s_ctx
// {
// 	t_stack	a;
// 	t_stack	b;
// 	int		ops[OP_COUNT];
// 	int		total;
// }	t_ctx;

// void	log_op(t_ctx *c, t_op op, const char *name);
// void	sa(t_ctx *c);
// void	sb(t_ctx *c);
// void	ss(t_ctx *c);
// void	pa(t_ctx *c);
// void	pb(t_ctx *c);
// void	ra(t_ctx *c);
// void	rb(t_ctx *c);
// void	rr(t_ctx *c);
// void	rra(t_ctx *c);
// void	rrb(t_ctx *c);
// void	rrr(t_ctx *c);

// #endif