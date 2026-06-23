/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/16 17:12:01 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/16 17:12:03 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

/*
** Maillon d'une pile (liste doublement chainee).
**   value : la valeur entiere fournie en argument.
**   index : rang normalise de la valeur dans [0, size-1] (0 = plus petit).
**           On trie sur cet index : transformer des entiers quelconques en
**           positions contigues simplifie tous les calculs de cout.
*/
typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

/*
** Pile.
**   top    : sommet, element manipule par sa/pa/ra...
**   bottom : base, acces O(1) indispensable aux rotations inverses (rra/rrb).
**   size   : nombre d'elements, maintenu a jour pour rester en O(1).
*/
typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

/*
** Strategie de tri demandee en option (drapeaux --simple ... --adaptive).
**   ADAPTIVE : choix automatique selon la taille (defaut).
**   SIMPLE   : tri selection (pedagogique, beaucoup de coups mais clair).
**   MEDIUM   : algorithme du cout sans pre-tri de B.
**   COMPLEX  : algorithme du cout avec pre-tri de B (le plus performant).
*/
typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

/* parsing.c */
int		parse_arguments(int argc, char **argv, t_stack *a);

/* flags.c */
int		parse_options(int argc, char **argv, t_strategy *strat, int *bench);
char	*strategy_name(t_strategy strat);

/* split_utils.c */
char	**ft_split_ws(const char *s);
void	free_split(char **arr);

/* errors.c */
int		is_valid_integer(const char *str);
int		parse_int(const char *str, int *out);
int		has_duplicate(t_stack *a, int value);

/* stack_utils.c */
t_stack	stack_new(void);
t_node	*node_new(int value);
void	stack_push_bottom(t_stack *s, t_node *n);
void	stack_clear(t_stack *s);

/* utils.c */
int		stack_is_sorted(t_stack *s);
t_node	*stack_min(t_stack *s);
t_node	*stack_max(t_stack *s);
int		node_position(t_stack *s, t_node *n);
void	assign_indices(t_stack *a);

/* utils_cost.c */
int		abs_int(int n);
int		rotation_cost(int pos, int size);
int		total_cost(int cost_a, int cost_b);
int		target_position(t_stack *a, int b_index);

/* operations_swap.c */
void	sa(t_stack *a, int print);
void	sb(t_stack *b, int print);
void	ss(t_stack *a, t_stack *b);

/* operations_push.c */
void	pa(t_stack *a, t_stack *b, int print);
void	pb(t_stack *a, t_stack *b, int print);

/* operations_rotate.c */
void	ra(t_stack *a, int print);
void	rb(t_stack *b, int print);
void	rr(t_stack *a, t_stack *b);

/* operations_reverse.c */
void	rra(t_stack *a, int print);
void	rrb(t_stack *b, int print);
void	rrr(t_stack *a, t_stack *b);

/* algorithm.c */
void	sort_stack(t_stack *a, t_stack *b, t_strategy strat);
void	sort_three(t_stack *a);
void	sort_small(t_stack *a, t_stack *b);
void	turk_sort(t_stack *a, t_stack *b, int presort);

/* push_phase.c */
void	fill_stack_b(t_stack *a, t_stack *b);
void	push_plain(t_stack *a, t_stack *b);

/* sort_simple.c */
void	sort_simple(t_stack *a, t_stack *b);

/* algo_cost.c */
t_node	*find_cheapest(t_stack *a, t_stack *b);
void	execute_move(t_stack *a, t_stack *b, t_node *target);
void	final_rotate(t_stack *a);

/* ops_io.c */
int		ops_count(int delta);
void	put_op(char *op);

/* bench.c */
int		count_disorder(t_stack *a);
void	print_bench(char *strat, int disorder, int ops);

#endif
