/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 18:53:29 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 16:08:29 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../parsing/parsing.h"
#include "expansion.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_fill_wild_args
{
	char	**res;
	char	**old;
	char	**new;
	int		idx;
}			t_fill_wild_args;

char	*handle_dollar_expansion(char **arg, int i, int *j, t_ms *ms)
{
	char	*tmp;

	tmp = NULL;
	if (!ms || !arg || !j)
		return (NULL);
	if (arg[i][*j] == '$')
	{
		tmp = replace_variable(ms, arg[i]);
		if (!tmp || tmp[0] == '\0')
			return (NULL);
		arg[i] = tmp;
		*j = -1;
	}
	return (tmp);
}

static char	**alloc_wild_list(t_ms *ms, char **old, char **new, int idx)
{
	int		size;
	char	**res;

	if (!ms || !old || !new || !new[0] || idx >= ft_arrlen(old))
		return (NULL);
	size = ft_arrlen(old) - 1 + ft_arrlen(new);
	res = ft_malloc(&ms->mlc_tmp, T_CHAR_TAB, size + 1);
	return (res);
}

static int	fill_wild(t_ms *ms, t_fill_wild_args *a)
{
	int	i;
	int	o;
	int	n;

	if (!ms || !a || !a->res || !a->old || !a->new)
		return (0);
	i = 0;
	o = 0;
	n = 0;
	while (i < a->idx)
		a->res[i++] = a->old[o++];
	o++;
	while (a->new[n])
	{
		a->res[i] = remove_grouping_quotes(ms, a->new[n]);
		if (!a->res[i])
			return (0);
		n++;
		i++;
	}
	while (a->old[o])
		a->res[i++] = a->old[o++];
	a->res[i] = NULL;
	return (1);
}

char	**insert_wild_exp(t_ms *ms, char **old, int idx, char **new)
{
	char				**res;
	t_fill_wild_args	args;

	res = alloc_wild_list(ms, old, new, idx);
	if (!res)
		return (old);
	{
		args.res = res;
		args.old = old;
		args.new = new;
		args.idx = idx;
		if (!fill_wild(ms, &args))
			return (old);
	}
	return (res);
}
