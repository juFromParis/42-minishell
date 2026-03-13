/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:43:05 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:23:13 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"
#include "../exec/exec.h"
#include "../utils/utils.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

char	**get_directory_entries(void)
{
	DIR		*d;
	char	**entries;
	int		count;

	d = NULL;
	count = count_dir_entries();
	if (count < 0)
		return (NULL);
	entries = safe_malloc_entries(count);
	if (!entries)
		return (NULL);
	entries = init_entries(entries, d);
	return (entries);
}

static int	compact_entries(char **entries, int j, int found)
{
	if (found)
		entries[j] = NULL;
	return (found);
}

int	filter_entries(char **entries, const char *rmv)
{
	int	i;
	int	j;
	int	found;

	i = 0;
	j = 0;
	found = 0;
	while (entries[i])
	{
		if (ft_strnstr(entries[i], rmv, ft_strlen(entries[i])) == NULL)
		{
			found = 1;
			free(entries[i]);
		}
		else if (found)
			entries[j++] = entries[i];
		else
			j++;
		i++;
	}
	return (compact_entries(entries, j, found));
}

int	filter_entries_dot_start(char **entries, char *rmv)
{
	int	i;
	int	j;
	int	found;

	i = 0;
	j = 0;
	found = 0;
	while (entries[i])
	{
		if (ft_strncmp(entries[i], rmv, ft_strlen(rmv)) == 0 && rmv[0] == '.')
		{
			found = 1;
			free(entries[i]);
		}
		else if (found)
			entries[j++] = entries[i];
		else
			j++;
		i++;
	}
	return (compact_entries(entries, j, found));
}
