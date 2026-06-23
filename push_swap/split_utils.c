/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 23:57:15 by leguiber          #+#    #+#             */
/*   Updated: 2026/06/17 23:57:18 by leguiber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Vrai si c est un separateur (espace ou tabulation). O(1). */
static int	is_ws(char c)
{
	return (c == ' ' || c == '\t');
}

/* Compte le nombre de mots (suites de non-separateurs). O(n). */
static int	count_words(const char *s)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && is_ws(s[i]))
			i++;
		if (s[i] && !is_ws(s[i]))
			count++;
		while (s[i] && !is_ws(s[i]))
			i++;
	}
	return (count);
}

/* Duplique le mot situe dans [start, end[. Renvoie NULL si malloc echoue. */
static char	*alloc_word(const char *s, int start, int end)
{
	char	*word;
	int		i;

	word = malloc(sizeof(char) * (end - start + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = s[start++];
	word[i] = '\0';
	return (word);
}

/*
** But   : extraire le mot courant de s (a partir de *i) puis le stocker dans
**         arr[*w], en avancant les deux curseurs. Renvoie 0 si malloc echoue.
** Complexite : O(longueur du mot).
*/
static int	add_word(char **arr, const char *s, int *i, int *w)
{
	int	start;

	start = *i;
	while (s[*i] && !is_ws(s[*i]))
		(*i)++;
	arr[*w] = alloc_word(s, start, *i);
	if (!arr[*w])
		return (0);
	(*w)++;
	return (1);
}

/*
** But        : decouper s en tableau de mots termine par NULL.
** Robustesse : si une allocation echoue en cours de route, on libere tout
**              ce qui a deja ete alloue avant de renvoyer NULL (zero fuite).
** Complexite : O(n).
*/
char	**ft_split_ws(const char *s)
{
	char	**arr;
	int		i;
	int		w;

	arr = malloc(sizeof(char *) * (count_words(s) + 1));
	if (!arr)
		return (NULL);
	i = 0;
	w = 0;
	while (s[i])
	{
		while (s[i] && is_ws(s[i]))
			i++;
		if (s[i] && !add_word(arr, s, &i, &w))
			return (free_split(arr), NULL);
	}
	arr[w] = NULL;
	return (arr);
}
