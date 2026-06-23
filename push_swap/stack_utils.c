/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:57:21 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:23 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Renvoie une pile vide initialisee. O(1). */
t_stack	stack_new(void)
{
	t_stack	s;

	s.top = NULL;
	s.bottom = NULL;
	s.size = 0;
	return (s);
}

/* Cree un maillon isole portant value (index calcule plus tard). O(1). */
t_node	*node_new(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->index = 0;
	node->prev = NULL;
	node->next = NULL;
	return (node);
}

/*
** But        : ajouter un maillon a la base de la pile.
** Pourquoi   : empiler par la base preserve l'ordre des arguments, le 1er
**              argument restant ainsi au sommet (comportement attendu). O(1).
*/
void	stack_push_bottom(t_stack *s, t_node *n)
{
	if (!s->top)
	{
		s->top = n;
		s->bottom = n;
		n->prev = NULL;
		n->next = NULL;
	}
	else
	{
		n->prev = s->bottom;
		n->next = NULL;
		s->bottom->next = n;
		s->bottom = n;
	}
	s->size++;
}

/* Libere tous les maillons et remet la pile a vide. O(n). */
void	stack_clear(t_stack *s)
{
	t_node	*cur;
	t_node	*next;

	cur = s->top;
	while (cur)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	s->top = NULL;
	s->bottom = NULL;
	s->size = 0;
}
