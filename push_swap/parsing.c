/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/16 17:12:13 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/16 17:12:15 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Libere un tableau de chaines termine par NULL (issu de ft_split_ws). O(n). */
void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

/*
** But        : valider puis empiler un token (un nombre).
** Etapes     : format entier -> bornes int -> doublon -> creation maillon.
** Retour     : 1 si OK, 0 sinon (erreur remontee a l'appelant).
** Complexite : O(n) a cause du test de doublon (parcours de la pile).
*/
static int	parse_token(t_stack *a, const char *tok)
{
	int		value;
	t_node	*node;

	if (!parse_int(tok, &value))
		return (0);
	if (has_duplicate(a, value))
		return (0);
	node = node_new(value);
	if (!node)
		return (0);
	stack_push_bottom(a, node);
	return (1);
}

/*
** But        : decouper un argument et empiler tous ses nombres.
** Robustesse : une erreur libere le split courant ; la pile partiellement
**              construite est liberee par l'appelant (main). Un argument vide
**              ou ne contenant que des espaces est invalide.
** Complexite : O(n^2) (le test de doublon domine).
*/
static int	parse_one_arg(t_stack *a, char *arg)
{
	char	**tokens;
	int		j;

	tokens = ft_split_ws(arg);
	if (!tokens || !tokens[0])
		return (free_split(tokens), 0);
	j = 0;
	while (tokens[j])
	{
		if (!parse_token(a, tokens[j]))
			return (free_split(tokens), 0);
		j++;
	}
	free_split(tokens);
	return (1);
}

/*
** But   : parcourir argv en ignorant les options (--xxx) deja traitees par
**         parse_options, et empiler les nombres restants.
** Note  : un nombre negatif commence par un seul '-', jamais par "--".
** Complexite : O(n^2).
*/
int	parse_arguments(int argc, char **argv, t_stack *a)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!(argv[i][0] == '-' && argv[i][1] == '-'))
			if (!parse_one_arg(a, argv[i]))
				return (0);
		i++;
	}
	return (1);
}
