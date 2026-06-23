/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:10:42 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:10:45 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But        : tester si la pile est triee par ordre croissant (sommet=min).
** Complexite : O(n).
*/
int	stack_is_sorted(t_stack *s)
{
	t_node	*cur;

	cur = s->top;
	while (cur && cur->next)
	{
		if (cur->value > cur->next->value)
			return (0);
		cur = cur->next;
	}
	return (1);
}

/* Renvoie le maillon d'index minimal (plus petite valeur). O(n). */
t_node	*stack_min(t_stack *s)
{
	t_node	*cur;
	t_node	*min;

	min = s->top;
	cur = s->top;
	while (cur)
	{
		if (cur->index < min->index)
			min = cur;
		cur = cur->next;
	}
	return (min);
}

/* Renvoie le maillon d'index maximal (plus grande valeur). O(n). */
t_node	*stack_max(t_stack *s)
{
	t_node	*cur;
	t_node	*max;

	max = s->top;
	cur = s->top;
	while (cur)
	{
		if (cur->index > max->index)
			max = cur;
		cur = cur->next;
	}
	return (max);
}

/* Renvoie la position de n depuis le sommet (0 = sommet). O(n). */
int	node_position(t_stack *s, t_node *n)
{
	t_node	*cur;
	int		pos;

	cur = s->top;
	pos = 0;
	while (cur)
	{
		if (cur == n)
			return (pos);
		cur = cur->next;
		pos++;
	}
	return (-1);
}

/*
** But        : attribuer a chaque maillon son rang (index) dans [0, size-1].
** Methode    : l'index d'une valeur = nombre de valeurs strictement plus
**              petites qu'elle (comptage par rang). Sans doublon, les rangs
**              sont uniques. Trier ces index revient a trier les valeurs.
** Complexite : O(n^2) (acceptable, et sans allocation supplementaire).
*/
void	assign_indices(t_stack *a)
{
	t_node	*cur;
	t_node	*other;
	int		rank;

	cur = a->top;
	while (cur)
	{
		rank = 0;
		other = a->top;
		while (other)
		{
			if (other->value < cur->value)
				rank++;
			other = other->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}
