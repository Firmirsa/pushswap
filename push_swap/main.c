/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/16 17:12:27 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/16 17:12:29 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Libere A, signale l'erreur sur stderr et renvoie le code de sortie 1. */
static int	fail(t_stack *a)
{
	stack_clear(a);
	write(2, "Error\n", 6);
	return (1);
}

/*
** But : lancer le tri selon la strategie ; en mode bench, mesurer le desordre
**       initial puis publier les metriques sur stderr (les coups restent sur
**       stdout). On mesure le desordre AVANT le tri, car il modifie la pile.
*/
static void	run(t_stack *a, t_stack *b, t_strategy strat, int bench)
{
	int	disorder;

	disorder = 0;
	if (bench)
		disorder = count_disorder(a);
	sort_stack(a, b, strat);
	if (bench)
		print_bench(strategy_name(strat), disorder, ops_count(0));
}

/*
** But      : orchestrer le programme et garantir l'absence de fuite memoire.
** Cas geres:
**   - aucun argument           -> on ne fait rien, sortie 0 (silencieuse).
**   - argument/option invalide -> "Error\n" sur stderr, liberation, sortie 1.
**   - liste deja triee / 1 elt -> sort_stack ne produit aucun coup.
** Complexite : dominee par le tri (cf. algorithm.c).
*/
int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_strategy	strat;
	int			bench;

	a = stack_new();
	b = stack_new();
	strat = ADAPTIVE;
	bench = 0;
	if (argc < 2)
		return (0);
	if (!parse_options(argc, argv, &strat, &bench))
		return (fail(&a));
	if (!parse_arguments(argc, argv, &a))
		return (fail(&a));
	assign_indices(&a);
	run(&a, &b, strat, bench);
	stack_clear(&a);
	stack_clear(&b);
	return (0);
}
