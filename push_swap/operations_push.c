/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_push.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:56:43 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:56:46 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Deplace le sommet de B vers le sommet de A. O(1). */
void	pa(t_stack *a, t_stack *b, int print)
{
	t_node	*node;

	if (b->size == 0)
		return ;
	node = b->top;
	b->top = node->next;
	if (b->top)
		b->top->prev = NULL;
	else
		b->bottom = NULL;
	b->size--;
	node->prev = NULL;
	node->next = a->top;
	if (a->top)
		a->top->prev = node;
	else
		a->bottom = node;
	a->top = node;
	a->size++;
	if (print)
		put_op("pa\n");
}

/* Deplace le sommet de A vers le sommet de B. O(1). */
void	pb(t_stack *a, t_stack *b, int print)
{
	t_node	*node;

	if (a->size == 0)
		return ;
	node = a->top;
	a->top = node->next;
	if (a->top)
		a->top->prev = NULL;
	else
		a->bottom = NULL;
	a->size--;
	node->prev = NULL;
	node->next = b->top;
	if (b->top)
		b->top->prev = node;
	else
		b->bottom = node;
	b->top = node;
	b->size++;
	if (print)
		put_op("pb\n");
}
