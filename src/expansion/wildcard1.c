/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 12:32:41 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/25 18:09:00 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"
#include "../utils/utils.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

static int	check_start_match(char *entry, char **parts, int start_flag,
		size_t *pos)
{
	if (start_flag && parts[0] && parts[0][0] != '\0')
	{
		if (ft_strncmp(entry, parts[0], ft_strlen(parts[0])) != 0)
			return (0);
		*pos = ft_strlen(parts[0]);
		return (1);
	}
	return (1);
}

static void	init_match_ordered(char **parts, int *last_idx)
{
	int	idx;

	idx = 0;
	*last_idx = -1;
	while (parts[idx])
	{
		if (parts[idx][0] != '\0')
			*last_idx = idx;
		idx++;
	}
}

static int	check_end_match(char *entry, char **parts, int end_flag,
		int last_idx)
{
	if (end_flag && last_idx >= 0)
		if (ft_revstrncmp(entry, parts[last_idx],
				ft_strlen(parts[last_idx])) != 0)
			return (0);
	return (1);
}

static int	match_ok(char *entry, char **parts, int start_flg, int end_flag)
{
	size_t	pos;
	int		last_idx;
	int		idx;
	char	*found;

	pos = 0;
	init_match_ordered(parts, &last_idx);
	if (!check_start_match(entry, parts, start_flg, &pos))
		return (0);
	idx = 0;
	if (start_flg && parts[0] && parts[0][0] != '\0')
		idx = 1;
	while (parts[idx])
	{
		if (parts[idx][0] != '\0')
		{
			found = ft_strnstr(entry + pos, parts[idx], ft_strlen(entry + pos));
			if (!found)
				return (0);
			pos = (size_t)(found - entry) + ft_strlen(parts[idx]);
		}
		idx++;
	}
	return (check_end_match(entry, parts, end_flag, last_idx));
}

char	**apply_pattern_filters(char **entries, char **split_pattern,
		t_wildcard_opts *opts)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!opts->include_dotfiles)
		filter_entries_dot_start(entries, ".");
	while (entries[i])
	{
		if (match_ok(entries[i], split_pattern, opts->start_flag,
				opts->end_flag))
			entries[j++] = entries[i];
		else
			free(entries[i]);
		i++;
	}
	entries[j] = NULL;
	return (entries);
}
