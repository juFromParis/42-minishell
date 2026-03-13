/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard4.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:43:08 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/25 18:10:11 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"
#include "../exec/exec.h"
#include "../utils/utils.h"
#include "expansion.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

int	parse_pattern(char *pattern, int *start_flag, int *end_flag)
{
	if (!pattern)
		return (0);
	*start_flag = 0;
	*end_flag = 0;
	if (pattern[0] != '*')
		*start_flag = 1;
	if (pattern[ft_strlen(pattern) - 1] != '*')
		*end_flag = 1;
	return (1);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static void	restore_literal_wildcards(char **split_pattern)
{
	int	i;
	int	j;

	if (!split_pattern)
		return ;
	i = 0;
	while (split_pattern[i])
	{
		j = 0;
		while (split_pattern[i][j])
		{
			if (split_pattern[i][j] == WILDCARD_LITERAL_MARKER)
				split_pattern[i][j] = '*';
			j++;
		}
		i++;
	}
}

char	**expand_wildcard(char *pattern)
{
	char			**split_pattern;
	char			**entries;
	t_wildcard_opts	opts;

	if (!pattern || pattern[0] == '\0')
		return (NULL);
	entries = get_directory_entries();
	if (!entries)
		return (NULL);
	if (!parse_pattern(pattern, &opts.start_flag, &opts.end_flag))
	{
		free_split(entries);
		return (NULL);
	}
	opts.include_dotfiles = (pattern[0] == '.');
	split_pattern = ft_split(pattern, '*');
	if (!split_pattern)
		return (free_split(entries), NULL);
	restore_literal_wildcards(split_pattern);
	entries = apply_pattern_filters(entries, split_pattern, &opts);
	free_split(split_pattern);
	return (entries);
}
