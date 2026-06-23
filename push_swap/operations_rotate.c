/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rotate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:56:53 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:56:55 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Le sommet de A devient sa base. O(1) grace au pointeur bottom. */
void	ra(t_stack *a, int print)
{
	t_node	*node;

	if (a->size < 2)
		return ;
	node = a->top;
	a->top = node->next;
	a->top->prev = NULL;
	node->next = NULL;
	node->prev = a->bottom;
	a->bottom->next = node;
	a->bottom = node;
	if (print)
		put_op("ra\n");
}

/* Le sommet de B devient sa base. O(1). */
void	rb(t_stack *b, int print)
{
	t_node	*node;

	if (b->size < 2)
		return ;
	node = b->top;
	b->top = node->next;
	b->top->prev = NULL;
	node->next = NULL;
	node->prev = b->bottom;
	b->bottom->next = node;
	b->bottom = node;
	if (print)
		put_op("rb\n");
}

/* ra et rb simultanes, comptes comme une seule operation. O(1). */
void	rr(t_stack *a, t_stack *b)
{
	ra(a, 0);
	rb(b, 0);
	put_op("rr\n");
}
