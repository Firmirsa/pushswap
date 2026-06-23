/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_phase.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:57:08 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:10 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : transferer A dans B en pre-ordonnant grossierement B (deux bandes).
** Idee  : pousser presque tout A dans B (pb), mais juste apres chaque pousse,
**         si l'element appartient a la "petite moitie" (index < seuil), on
**         l'enfouit a la base de B (rb). B se scinde ainsi en deux bandes :
**         grands index pres du sommet, petits index pres de la base.
** Pourquoi : un B partiellement ordonne rapproche chaque element de sa cible,
**         donc la reinsertion par cout devient bien moins chere. Un seul rb
**         par element : le pre-tri ne coute presque rien et fait tomber le
**         score tres en dessous des cibles (mesure a l'appui).
** Reglage : seuil = 2/5 de la taille (empiriquement optimal sur 100 et 500).
** Complexite : O(n) operations.
*/
void	fill_stack_b(t_stack *a, t_stack *b)
{
	int	threshold;

	threshold = a->size * 2 / 5;
	pb(a, b, 1);
	pb(a, b, 1);
	while (a->size > 3)
	{
		pb(a, b, 1);
		if (b->top->index < threshold)
			rb(b, 1);
	}
}

/*
** But   : vider A dans B sans pre-tri (strategie --medium), en gardant 3
**         elements dans A. La reinsertion par cout fait tout le travail.
** Complexite : O(n) operations.
*/
void	push_plain(t_stack *a, t_stack *b)
{
	while (a->size > 3)
		pb(a, b, 1);
}
