/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_swap.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:57:00 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:02 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Echange les deux maillons du sommet de A. O(1). */
void	sa(t_stack *a, int print)
{
	t_node	*first;
	t_node	*second;

	if (a->size < 2)
		return ;
	first = a->top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	else
		a->bottom = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	a->top = second;
	if (print)
		put_op("sa\n");
}

/* Echange les deux maillons du sommet de B. O(1). */
void	sb(t_stack *b, int print)
{
	t_node	*first;
	t_node	*second;

	if (b->size < 2)
		return ;
	first = b->top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	else
		b->bottom = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	b->top = second;
	if (print)
		put_op("sb\n");
}

/* sa et sb simultanes, comptes comme une seule operation. O(1). */
void	ss(t_stack *a, t_stack *b)
{
	sa(a, 0);
	sb(b, 0);
	put_op("ss\n");
}
