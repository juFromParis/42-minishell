/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 11:56:40 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:35:24 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"
#include "../inc/minishell.h"
#include <stdio.h>

static size_t	count_words(const char *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s == c)
		{
			in_word = 0;
		}
		else if (in_word == 0)
		{
			in_word = 1;
			count++;
		}
		s++;
	}
	return (count);
}

static void	free_all2(char **arr, size_t n)
{
	while (n--)
		free(arr[n]);
	free(arr);
}

static char	*word_dup(const char *start, size_t len)
{
	char	*word;
	size_t	i;

	i = 0;
	word = (char *)malloc(len + 1);
	if (!word)
		return (NULL);
	while (i < len)
	{
		word[i] = start[i];
		i++;
	}
	word[len] = '\0';
	return (word);
}

static char	**array_dup_path(char **result, const char *s)
{
	size_t	i;
	size_t	j;
	size_t	start;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == '/')
			i++;
		start = i;
		while (s[i] && s[i] != '/')
			i++;
		if (i > start)
		{
			result[j] = ft_strjoin("/", word_dup(s + start, i + 1 - start));
			if (!result[j++])
			{
				free_all2(result, j - 1);
				return (NULL);
			}
		}
	}
	result[j] = NULL;
	return (result);
}

char	**ft_split_path(const char *s, char c)
{
	char	**result;

	if (!s)
		return (NULL);
	result = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!result)
		return (NULL);
	if (!array_dup_path(result, s))
		return (NULL);
	return (result);
}
