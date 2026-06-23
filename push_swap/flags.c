/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:10:03 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:10:05 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Compare deux chaines : renvoie 0 si egales (comme strcmp). O(longueur). */
static int	ft_strcmp(char *a, char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i++;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

/*
** But   : interpreter une option et mettre a jour la strategie ou le bench.
** Retour: 1 si l'option est connue, 0 sinon (option invalide -> erreur).
** Complexite : O(1).
*/
static int	set_option(char *s, t_strategy *strat, int *bench)
{
	if (!ft_strcmp(s, "--simple"))
		*strat = SIMPLE;
	else if (!ft_strcmp(s, "--medium"))
		*strat = MEDIUM;
	else if (!ft_strcmp(s, "--complex"))
		*strat = COMPLEX;
	else if (!ft_strcmp(s, "--adaptive"))
		*strat = ADAPTIVE;
	else if (!ft_strcmp(s, "--bench"))
		*bench = 1;
	else
		return (0);
	return (1);
}

/*
** But   : parcourir argv et traiter les options (arguments debutant par "--").
**         Les nombres (et nombres negatifs en "-") sont ignores ici.
** Retour: 0 si une option est inconnue (declenche "Error"), 1 sinon.
** Complexite : O(argc).
*/
int	parse_options(int argc, char **argv, t_strategy *strat, int *bench)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
			if (!set_option(argv[i], strat, bench))
				return (0);
		i++;
	}
	return (1);
}

/* Renvoie le libelle textuel d'une strategie (pour le bloc --bench). O(1). */
char	*strategy_name(t_strategy strat)
{
	if (strat == SIMPLE)
		return ("simple");
	if (strat == MEDIUM)
		return ("medium");
	if (strat == COMPLEX)
		return ("complex");
	return ("adaptive");
}
