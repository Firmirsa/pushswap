/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:09:55 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 00:09:58 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** But        : verifier qu'une chaine represente un entier decimal valide.
** Accepte    : un signe optionnel (+/-) suivi d'au moins un chiffre.
** Refuse     : chaine vide, signe seul, tout caractere non numerique.
** Complexite : O(longueur).
*/
int	is_valid_integer(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[0] == '+' || str[0] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/*
** Conversion str -> long avec garde anti-debordement.
** On accumule, et des que la valeur depasse largement la plage int on
** s'arrete : la valeur reste bornee (pas d'overflow du long lui-meme), et le
** controle de plage dans parse_int rejettera ensuite l'entree. O(longueur).
*/
static long	ft_atol(const char *str)
{
	long	result;
	int		i;
	int		sign;

	result = 0;
	i = 0;
	sign = 1;
	if (str[0] == '+')
		i++;
	else if (str[0] == '-')
	{
		sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		if (result > 3000000000L)
			return (sign * result);
		i++;
	}
	return (sign * result);
}

/*
** But        : valider le format ET les bornes (INT_MIN..INT_MAX).
** Retour     : 1 + valeur ecrite dans *out, ou 0 si invalide/hors bornes.
** Complexite : O(longueur).
*/
int	parse_int(const char *str, int *out)
{
	long	value;

	if (!is_valid_integer(str))
		return (0);
	value = ft_atol(str);
	if (value > INT_MAX || value < INT_MIN)
		return (0);
	*out = (int)value;
	return (1);
}

/*
** But        : detecter si une valeur est deja presente dans la pile.
** Complexite : O(n) par appel (O(n^2) sur l'ensemble du parsing).
*/
int	has_duplicate(t_stack *a, int value)
{
	t_node	*cur;

	cur = a->top;
	while (cur)
	{
		if (cur->value == value)
			return (1);
		cur = cur->next;
	}
	return (0);
}
