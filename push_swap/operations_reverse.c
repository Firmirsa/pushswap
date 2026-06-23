/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_reverse.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:56:48 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:56:50 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* La base de A devient son sommet. O(1) grace aux liens prev. */
void	rra(t_stack *a, int print)
{
	t_node	*node;

	if (a->size < 2)
		return ;
	node = a->bottom;
	a->bottom = node->prev;
	a->bottom->next = NULL;
	node->prev = NULL;
	node->next = a->top;
	a->top->prev = node;
	a->top = node;
	if (print)
		put_op("rra\n");
}

/* La base de B devient son sommet. O(1). */
void	rrb(t_stack *b, int print)
{
	t_node	*node;

	if (b->size < 2)
		return ;
	node = b->bottom;
	b->bottom = node->prev;
	b->bottom->next = NULL;
	node->prev = NULL;
	node->next = b->top;
	b->top->prev = node;
	b->top = node;
	if (print)
		put_op("rrb\n");
}

/* rra et rrb simultanes, comptes comme une seule operation. O(1). */
void	rrr(t_stack *a, t_stack *b)
{
	rra(a, 0);
	rrb(b, 0);
	put_op("rrr\n");
}
