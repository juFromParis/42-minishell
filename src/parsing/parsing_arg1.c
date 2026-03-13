/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_arg1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 10:34:19 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 14:20:32 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"

typedef struct s_gen_list
{
	char	**new_list;
	char	**old_list;
	char	**new_args;
	size_t	wild_index;
}	t_gen_list;

void	free_str_array_partial(char **arr, size_t n)
{
	(void)arr;
	(void)n;
}

char	**add_arg(t_ms *ms, char **old_list, int size, char *new_arg)
{
	char	**new_list;
	int		i;

	if (!ms)
		return (NULL);
	if (!new_arg)
		return (old_list);
	new_list = ft_malloc(&ms->mlc_tmp, T_CHAR_TAB, (size_t)size + 2);
	if (!new_list)
		return (NULL);
	i = 0;
	while (i < size)
	{
		new_list[i] = old_list[i];
		i++;
	}
	new_list[i] = ft_strdup_m(ms, new_arg);
	if (!new_list[i])
		return (NULL);
	new_list[i + 1] = NULL;
	return (new_list);
}

int	copy_new_args(t_ms *ms, char **new_list, char **new_args,
		size_t start_index)
{
	size_t	j;
	size_t	new_size;

	if (!ms || !new_list || !new_args)
		return (0);
	new_size = ft_arrlen(new_args);
	j = 0;
	while (j < new_size)
	{
		new_list[start_index + j] = ft_strdup_m(ms, new_args[j]);
		if (!new_list[start_index + j])
			return (0);
		j++;
	}
	return (1);
}

int	gen_new_list(t_ms *ms, t_gen_list *g)
{
	size_t	i;
	size_t	new_size;

	if (!ms || !g || !g->new_list || !g->old_list || !g->new_args)
		return (0);
	i = 0;
	while (i < g->wild_index)
	{
		g->new_list[i] = g->old_list[i];
		i++;
	}
	new_size = ft_arrlen(g->new_args);
	if (!copy_new_args(ms, g->new_list, g->new_args, i))
		return (0);
	i += new_size;
	while (g->old_list[g->wild_index + 1])
	{
		g->new_list[i] = g->old_list[g->wild_index + 1];
		g->wild_index++;
		i++;
	}
	g->new_list[i] = NULL;
	return (1);
}
