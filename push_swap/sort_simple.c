/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:10:36 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:47 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : tri selection (strategie --simple), volontairement basique et lisible.
** Idee  : tant qu'il reste des elements dans A, amener le minimum courant au
**         sommet par la rotation la moins couteuse, puis le pousser dans B.
**         B se remplit donc du plus petit (au fond) au plus grand (au sommet) ;
**         les pa successifs reconstituent A trie par ordre croissant.
** Note  : beaucoup de coups (O(n^2)) mais toujours correct, quel que soit n.
** Complexite : O(n^2) operations.
*/
void	sort_simple(t_stack *a, t_stack *b)
{
	int	pos;

	while (a->size > 0)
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
	while (b->size > 0)
		pa(a, b, 1);
}
