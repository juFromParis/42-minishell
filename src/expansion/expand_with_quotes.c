/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_with_quotes.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 17:51:32 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 16:08:41 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "expansion.h"

char	*get_home_directory(t_env *env)
{
	char	*home;

	home = get_env_value(env, "HOME");
	if (home && *home)
		return (home);
	return (NULL);
}

static int	skip_dollar_dquote(char *str, int *i, char quote)
{
	if (quote == 0 && str[*i] == '$' && str[*i + 1] == '"')
	{
		(*i)++;
		return (1);
	}
	return (0);
}

static char	*expand_all_cond(t_ms *ms, char *str, char *output, int unquote)
{
	char	quote;
	int		i;
	int		ret;

	quote = 0;
	i = 0;
	while (str[i])
	{
		if (unquote && check_quotes(ms, str, &i, &quote))
			continue ;
		if (skip_dollar_dquote(str, &i, quote))
			continue ;
		ret = 0;
		if (quote == 0)
			ret = check_tilde(ms, str, &i, &output);
		if (ret == 0 && quote != '\'')
			ret = check_dollar(ms, str, &i, &output);
		if (ret < 0)
			return (NULL);
		if (ret > 0)
			continue ;
		if (ft_append_char_m(ms, &output, str[i++]) < 0)
			return (NULL);
	}
	return (output);
}

char	*expand_and_unquote(t_ms *ms, char *str, int unquote)
{
	char	*output;

	if (!ms || !str || !ms->env)
		return (NULL);
	output = NULL;
	output = expand_all_cond(ms, str, output, unquote);
	if (!output)
	{
		output = ft_strdup_m(ms, "");
	}
	return (output);
}
