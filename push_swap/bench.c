/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:09:45 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:09:47 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But   : mesurer le "desordre" de la pile = nombre d'inversions (paires hors
**         ordre). 0 = deja triee ; n(n-1)/2 = ordre inverse. Indicateur clair
**         de la difficulte de l'entree, calcule AVANT le tri.
** Complexite : O(n^2).
*/
int	count_disorder(t_stack *a)
{
	t_node	*cur;
	t_node	*nxt;
	int		inversions;

	inversions = 0;
	cur = a->top;
	while (cur)
	{
		nxt = cur->next;
		while (nxt)
		{
			if (cur->index > nxt->index)
				inversions++;
			nxt = nxt->next;
		}
		cur = cur->next;
	}
	return (inversions);
}

/* Ecrit un entier (gere le negatif) sur le descripteur fd. O(chiffres). */
void	ft_putnbr_fd(int n, int fd)
{
	long	v;
	char	c;

	v = n;
	if (v < 0)
	{
		write(fd, "-", 1);
		v = -v;
	}
	if (v > 9)
		ft_putnbr_fd((int)(v / 10), fd);
	c = (char)(v % 10) + '0';
	write(fd, &c, 1);
}

/* Ecrit une chaine sur le descripteur fd. O(longueur). */
void	ft_putstr_fd(char *s, int fd)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	write(fd, s, i);
}

/*
** But   : publier les metriques sur stderr (stdout reste reserve aux coups).
**         Format "cle: valeur" pour rester lisible et facile a analyser ; le
**         total_ops est isole sur sa ligne pour un releve sans ambiguite.
** Complexite : O(1).
*/
void	print_bench(char *strat, int disorder, int ops)
{
	ft_putstr_fd("[bench]\n", 2);
	ft_putstr_fd("strategy: ", 2);
	ft_putstr_fd(strat, 2);
	ft_putstr_fd("\ndisorder: ", 2);
	ft_putnbr_fd(disorder, 2);
	ft_putstr_fd("\ntotal_ops: ", 2);
	ft_putnbr_fd(ops, 2);
	ft_putstr_fd("\n", 2);
}
