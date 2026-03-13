/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard6.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 13:59:19 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/25 16:33:39 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expansion.h"
#include <stdio.h>
#include <stdlib.h>

static int	compact_entries(char **entries, int j, int found)
{
	if (found)
		entries[j] = NULL;
	return (found);
}

int	filter_entries_start(char **entries, char *rmv)
{
	int	i;
	int	j;
	int	found;

	i = 0;
	j = 0;
	found = 0;
	while (entries[i])
	{
		if (ft_strncmp(entries[i], rmv, ft_strlen(rmv)) != 0)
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
