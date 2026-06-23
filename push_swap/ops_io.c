/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_io.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:11:33 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:11:35 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : compteur global d'operations, sous forme de variable statique pour
**         rester conforme a la norme (pas de variable globale mutable).
**         delta > 0 : incremente ; delta == 0 : lit ; delta < 0 : remet a 0.
** Complexite : O(1).
*/
int	ops_count(int delta)
{
	static int	count = 0;

	if (delta < 0)
		count = 0;
	else
		count += delta;
	return (count);
}

/*
** But   : ecrire une operation sur stdout et l'enregistrer au compteur.
**         Source unique d'affichage des instructions : garantit que le total
**         (mode --bench) correspond exactement au flux emis.
** Complexite : O(longueur de op).
*/
void	put_op(char *op)
{
	int	i;

	i = 0;
	while (op[i])
		i++;
	write(1, op, i);
	ops_count(1);
}
