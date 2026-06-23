/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_cost.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:09:00 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:09:02 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : parmi tous les elements de B, trouver celui dont le replacement
**         dans A est le moins couteux (en tenant compte des rotations
**         simultanees rr/rrr, cf. total_cost dans utils_cost.c).
** Detail: pour chaque element on calcule
**           cost_b = cout pour l'amener au sommet de B,
**           cost_a = cout pour amener sa cible au sommet de A,
**         puis on combine les deux en un cout total comparable.
** Complexite : O(n_b * n_a) (target_position parcourt A).
*/
t_node	*find_cheapest(t_stack *a, t_stack *b)
{
	t_node	*cur;
	t_node	*best;
	int		best_cost;
	int		cost;
	int		pos;

	cur = b->top;
	best = NULL;
	best_cost = INT_MAX;
	pos = 0;
	while (cur)
	{
		cost = total_cost(
				rotation_cost(target_position(a, cur->index), a->size),
				rotation_cost(pos, b->size));
		if (cost < best_cost)
		{
			best_cost = cost;
			best = cur;
		}
		cur = cur->next;
		pos++;
	}
	return (best);
}

/*
** But   : ecouler la part commune des deux couts via des rotations simultanees.
** Math  : tant que cost_a et cost_b sont de meme signe, A et B tournent dans le
**         meme sens : rr (haut) ou rrr (bas) font les deux pour une operation.
** Complexite : O(min(|cost_a|, |cost_b|)).
*/
static void	rotate_both(t_stack *a, t_stack *b, int *cost_a, int *cost_b)
{
	while (*cost_a > 0 && *cost_b > 0)
	{
		rr(a, b);
		(*cost_a)--;
		(*cost_b)--;
	}
	while (*cost_a < 0 && *cost_b < 0)
	{
		rrr(a, b);
		(*cost_a)++;
		(*cost_b)++;
	}
}

/*
** But   : ecouler le surplus restant, propre a une seule pile, en rotations
**         simples (le signe isole ne peut plus etre mutualise).
** Complexite : O(|cost_a| + |cost_b|).
*/
static void	rotate_single(t_stack *a, t_stack *b, int cost_a, int cost_b)
{
	while (cost_a > 0)
	{
		ra(a, 1);
		cost_a--;
	}
	while (cost_a < 0)
	{
		rra(a, 1);
		cost_a++;
	}
	while (cost_b > 0)
	{
		rb(b, 1);
		cost_b--;
	}
	while (cost_b < 0)
	{
		rrb(b, 1);
		cost_b++;
	}
}

/*
** But   : amener la cible en position (simultane puis simple), puis la pa.
** Complexite : O(|cost_a| + |cost_b|) operations.
*/
void	execute_move(t_stack *a, t_stack *b, t_node *target)
{
	int	cost_a;
	int	cost_b;

	cost_a = rotation_cost(target_position(a, target->index), a->size);
	cost_b = rotation_cost(node_position(b, target), b->size);
	rotate_both(a, b, &cost_a, &cost_b);
	rotate_single(a, b, cost_a, cost_b);
	pa(a, b, 1);
}

/*
** But   : derniere etape, ramener le minimum au sommet de A (A est alors une
**         rotation de la suite triee ; on choisit le sens le moins couteux).
** Complexite : O(n).
*/
void	final_rotate(t_stack *a)
{
	int	pos;

	pos = node_position(a, stack_min(a));
	if (pos <= a->size / 2)
		while (pos-- > 0)
			ra(a, 1);
	else
	{
		pos = a->size - pos;
		while (pos-- > 0)
			rra(a, 1);
	}
}
