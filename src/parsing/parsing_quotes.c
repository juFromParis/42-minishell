/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_quotes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:48:10 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/03 17:19:13 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"

int	*add_int(t_ms *ms, int *old_list, int size, int new_val)
{
	int	*new_list;
	int	i;

	if (!ms)
		return (NULL);
	new_list = ft_malloc(&ms->mlc_tmp, T_INT, (size_t)size + 2);
	if (!new_list)
		return (NULL);
	i = 0;
	while (i < size)
	{
		new_list[i] = old_list[i];
		i++;
	}
	new_list[i] = new_val;
	new_list[i + 1] = -1;
	return (new_list);
}

int	quote_type(const char *s)
{
	int		i;
	char	quote;
	int		type;

	if (!s)
		return (0);
	i = 0;
	quote = 0;
	type = 0;
	while (s[i])
	{
		if ((s[i] == '\'' || s[i] == '"') && quote == 0)
		{
			quote = s[i];
			if (quote == '"')
				return (2);
			type = 1;
		}
		else if (quote && s[i] == quote)
			quote = 0;
		i++;
	}
	return (type);
}

static int	handle_grouping_quote(const char *str, int *i, char *quote)
{
	if ((str[*i] == '\'' || str[*i] == '"') && *quote == 0)
	{
		*quote = str[*i];
		(*i)++;
		return (1);
	}
	if (*quote != 0 && str[*i] == *quote)
	{
		*quote = 0;
		(*i)++;
		return (1);
	}
	return (0);
}

char	*remove_grouping_quotes(t_ms *ms, const char *str)
{
	char	*out;
	int		i;
	int		j;
	char	quote;

	if (!ms || !str)
		return (NULL);
	out = ft_malloc(&ms->mlc_tmp, T_CHAR, ft_strlen(str) + 1);
	if (!out)
		return (NULL);
	i = 0;
	j = 0;
	quote = 0;
	while (str[i])
	{
		if (handle_grouping_quote(str, &i, &quote))
			continue ;
		out[j++] = str[i++];
	}
	out[j] = '\0';
	return (out);
}
