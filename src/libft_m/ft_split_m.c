/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_m.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 14:36:06 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 14:39:22 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	word_count(char const *s, char c)
{
	int	i;
	int	count;
	int	is_word;

	i = 0;
	count = 0;
	is_word = 0;
	while (s[i])
	{
		if (s[i] != c && is_word == 0)
		{
			count++;
			is_word = 1;
		}
		else if (s[i] == c)
			is_word = 0;
		i++;
	}
	return (count);
}

static char	*set_word_m(t_ms *ms, char const *s, int start, char c)
{
	char	*word;
	int		i;
	int		j;
	int		len;

	i = start;
	len = 0;
	while (s[i] && s[i] != c)
	{
		len++;
		i++;
	}
	word = ft_malloc(&ms->mlc, T_CHAR, len + 1);
	if (!word)
		return (NULL);
	i = start;
	j = 0;
	while (s[i] && s[i] != c)
		word[j++] = s[i++];
	word[j] = '\0';
	return (word);
}

static char	**gen_array_m(t_ms *ms, char **array, char const *s, char c)
{
	int		i;
	int		level;
	int		new_word;
	char	*word;

	i = 0;
	level = 0;
	new_word = 0;
	while (s[i])
	{
		if (s[i] != c && !new_word)
		{
			word = set_word_m(ms, s, i, c);
			if (!word)
				return (NULL);
			array[level++] = word;
			new_word = 1;
		}
		else if (s[i] == c)
			new_word = 0;
		i++;
	}
	array[level] = NULL;
	return (array);
}

char	**ft_split_m(t_ms *ms, char const *s, char c)
{
	char	**array;
	int		count;

	if (!s)
		return (NULL);
	count = word_count(s, c);
	array = ft_malloc(&ms->mlc, T_CHAR_TAB, count + 1);
	if (!array)
		return (NULL);
	return (gen_array_m(ms, array, s, c));
}
