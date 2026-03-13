/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 19:56:28 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/04 14:48:47 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../parsing/parsing.h"
#include "expansion.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int	expand_wildcard_token(t_ms *ms, char ***arg, t_expand_helper *h)
{
	char	**matches;
	char	*pattern;
	size_t	k;

	if (!ms)
		return (0);
	pattern = build_wildcard_pattern((*arg)[h->i]);
	if (!pattern)
		return (0);
	matches = expand_wildcard(pattern);
	free(pattern);
	if (!matches || !matches[0])
	{
		if (matches)
			free_split(matches);
		return (0);
	}
	k = ft_arrlen(matches);
	*arg = insert_wild_exp(ms, *arg, h->i, matches);
	free_split(matches);
	if (k > 0)
		h->i += (k - 1);
	return (1);
}

static int	scan_token_chars(char **arg, t_ms *ms, t_expand_helper *h,
		int *has_wildcard)
{
	char	c;

	*has_wildcard = 0;
	h->j = 0;
	while (arg[h->i][h->j])
	{
		c = arg[h->i][h->j];
		h->state = update_quote_state(h->state, c);
		if (c == '$' && h->state == NONE)
		{
			if (!handle_dollar_expansion(arg, h->i, &h->j, ms))
				return (0);
		}
		if (h->state == NONE && c == '*')
			*has_wildcard = 1;
		h->j++;
	}
	return (1);
}

static int	try_expand_current_wildcard(t_ms *ms, char ***arg,
	t_expand_helper *h, int has_wildcard)
{
	if (h->state != NONE || !has_wildcard)
		return (0);
	if (!expand_wildcard_token(ms, arg, h))
		return (0);
	h->i++;
	return (1);
}

static char	**expand_loop(char **arg, t_ms *ms, t_expand_helper *h)
{
	int	has_wildcard;

	while (arg[h->i])
	{
		if (!scan_token_chars(arg, ms, h, &has_wildcard))
			return (arg);
		if (try_expand_current_wildcard(ms, &arg, h, has_wildcard))
			continue ;
		h->i++;
	}
	return (arg);
}

char	**expand_array(t_ms *ms, char **arg)
{
	t_expand_helper	h;

	if (!ms || !arg || !arg[0] || !ms->env)
		return (NULL);
	init_expand_helper(&h);
	if (!h.raw_list)
		return (NULL);
	arg = expand_loop(arg, ms, &h);
	free_exp_helper(&h);
	return (arg);
}
