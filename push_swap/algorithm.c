/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:08:50 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:08:53 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : trier exactement 3 elements en au plus 2 operations.
** Math  : il n'existe que 6 permutations de 3 index ; on les traite toutes
**         explicitement via les comparaisons (x, y, z) = sommet, milieu, base.
** Complexite : O(1).
*/
void	sort_three(t_stack *a)
{
	int	x;
	int	y;
	int	z;

	x = a->top->index;
	y = a->top->next->index;
	z = a->top->next->next->index;
	if (x > y && y < z && x < z)
		sa(a, 1);
	else if (x > y && y > z)
	{
		sa(a, 1);
		rra(a, 1);
	}
	else if (x > y && y < z && x > z)
		ra(a, 1);
	else if (x < y && y > z && x < z)
	{
		rra(a, 1);
		sa(a, 1);
	}
	else if (x < y && y > z && x > z)
		rra(a, 1);
}

/*
** But   : trier 4 ou 5 elements.
** Idee  : pousser les plus petits dans B un par un (toujours le min courant
**         amene au sommet par la rotation la moins couteuse), trier les 3
**         restants, puis tout remettre. L'ordre de remise se reconstitue
**         naturellement (le dernier pa replace le plus petit au sommet).
** Complexite : O(n) operations (<= 12 coups pour n = 5).
*/
void	sort_small(t_stack *a, t_stack *b)
{
	int	pos;

	while (a->size > 3)
	{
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
		pb(a, b, 1);
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b, 1);
}

/*
** But   : algorithme du cout (Turk) pour n > 5.
** Phase 1 : vider A dans B (pre-ordonne si presort) en gardant 3 elements.
** Phase 2 : trier ces 3 elements restants.
** Phase 3 : reinserer chaque element de B a sa place dans A en choisissant a
**           chaque tour le mouvement le moins couteux (cf. algo_cost.c).
** Phase 4 : tourner A pour ramener le minimum au sommet (tri final).
** presort : 1 -> pre-tri de B (--complex/--adaptive) ; 0 -> push brut
**           (--medium). Le pre-tri abaisse fortement le nombre de coups.
** Complexite : O(n^2) operations dans le pire cas, tres en deca en pratique.
*/
void	turk_sort(t_stack *a, t_stack *b, int presort)
{
	if (presort)
		fill_stack_b(a, b);
	else
		push_plain(a, b);
	sort_three(a);
	while (b->size > 0)
		execute_move(a, b, find_cheapest(a, b));
	final_rotate(a);
}

/*
** But   : aiguiller vers la strategie demandee (ou adaptee a la taille).
** Note  : on ne fait rien si la pile a moins de 2 elements ou est deja triee.
**         --medium se distingue de --complex/--adaptive uniquement pour n > 5
**         (push brut contre push pre-trie).
** Complexite : O(n) pour le test prealable.
*/
void	sort_stack(t_stack *a, t_stack *b, t_strategy strat)
{
	if (a->size < 2 || stack_is_sorted(a))
		return ;
	if (strat == SIMPLE)
		sort_simple(a, b);
	else if (a->size == 2)
		sa(a, 1);
	else if (a->size == 3)
		sort_three(a);
	else if (a->size <= 5)
		sort_small(a, b);
	else
		turk_sort(a, b, strat != MEDIUM);
}
