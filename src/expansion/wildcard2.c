/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:43:03 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/06 10:24:40 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../exec/exec.h"
#include "../utils/utils.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

int	count_dir_entries(void)
{
	DIR	*d;
	int	count;

	count = 0;
	d = opendir(".");
	if (!d)
	{
		perror("opendir");
		return (-1);
	}
	errno = 0;
	while ((readdir(d)) != NULL)
	{
		count++;
	}
	if (errno != 0)
	{
		perror("readdir");
		closedir(d);
		return (-1);
	}
	closedir(d);
	return (count);
}

char	**safe_malloc_entries(int count)
{
	char	**dir_entries;

	dir_entries = malloc(sizeof(char *) * (count + 1));
	if (!dir_entries)
	{
		perror("malloc");
		return (NULL);
	}
	dir_entries[count] = NULL;
	return (dir_entries);
}

void	init_helper(int err, DIR *d)
{
	if (err != 0)
	{
		perror("readdir");
		closedir(d);
		return ;
	}
}

static char	**init_entries_error(char **dir_entries, int index, DIR *d)
{
	perror("malloc");
	while (index > 0)
		free(dir_entries[--index]);
	closedir(d);
	return (NULL);
}

char	**init_entries(char **dir_entries, DIR *d)
{
	int				index;
	struct dirent	*dir;

	index = 0;
	d = opendir(".");
	if (!d)
	{
		perror("opendir");
		return (NULL);
	}
	errno = 0;
	dir = readdir(d);
	while (dir)
	{
		dir_entries[index] = malloc(sizeof(char) * (ft_strlen(dir->d_name)
					+ 1));
		if (!dir_entries[index])
			return (init_entries_error(dir_entries, index, d));
		ft_strcpy(dir_entries[index], dir->d_name);
		index++;
		dir = readdir(d);
	}
	dir_entries[index] = NULL;
	return (init_helper(errno, d), closedir(d), dir_entries);
}
