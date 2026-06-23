/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_cost.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:57:27 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:29 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Valeur absolue d'un entier. O(1). */
int	abs_int(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

/*
** But        : cout signe pour amener l'element en position pos au sommet.
** Math       : si pos est dans la moitie haute (pos <= size/2), il est plus
**              court de remonter (pos coups vers le haut). Sinon il est plus
**              court de redescendre : (pos - size) coups, valeur negative.
** Complexite : O(1).
*/
int	rotation_cost(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (pos - size);
}

/*
** But  : cout total combine pour positionner A et B puis faire un pa.
** Math : si cost_a et cost_b ont le MEME signe, les deux piles tournent dans
**        le meme sens : on mutualise via rr (haut) ou rrr (bas). Le nombre de
**        coups est alors max(|a|,|b|) (la rotation simultanee absorbe la part
**        commune ; seul le surplus de la pile la plus longue reste a faire).
**        Si les signes different, aucune mutualisation possible : |a| + |b|.
** Complexite : O(1).
*/
int	total_cost(int cost_a, int cost_b)
{
	if ((cost_a >= 0 && cost_b >= 0) || (cost_a <= 0 && cost_b <= 0))
	{
		if (abs_int(cost_a) > abs_int(cost_b))
			return (abs_int(cost_a));
		return (abs_int(cost_b));
	}
	return (abs_int(cost_a) + abs_int(cost_b));
}

/*
** But   : trouver dans A la position cible d'un element d'index b_index.
** Regle : A est maintenu trie ; l'element doit se glisser juste au-dessus du
**         plus petit element de A qui lui est superieur (son "successeur").
**         Si aucun element de A n'est superieur (b_index est le nouveau max),
**         il se place au-dessus du minimum de A (la pile est circulaire).
** Complexite : O(n).
*/
int	target_position(t_stack *a, int b_index)
{
	t_node	*cur;
	int		pos;
	int		best_pos;
	int		best_index;
	int		min_pos;

	cur = a->top;
	pos = 0;
	best_pos = -1;
	best_index = INT_MAX;
	min_pos = node_position(a, stack_min(a));
	while (cur)
	{
		if (cur->index > b_index && cur->index < best_index)
		{
			best_index = cur->index;
			best_pos = pos;
		}
		cur = cur->next;
		pos++;
	}
	if (best_pos == -1)
		return (min_pos);
	return (best_pos);
}
