/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_with_quotes_checks.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 09:45:43 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 16:10:04 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "expansion.h"
#include <unistd.h>

int	check_quotes(t_ms *ms, char *str, int *i, char *quote)
{
	(void)ms;
	if (*quote == 0 && (str[*i] == '\'' || str[*i] == '"'))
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

int	check_tilde(t_ms *ms, char *str, int *i, char **out)
{
	char	*home;

	if (!ms || !ms->env)
		return (0);
	if (*i != 0 || str[*i] != '~'
		|| (str[*i + 1] != '\0' && str[*i + 1] != '/'))
		return (0);
	home = get_home_directory(ms->env);
	if (!home || !*home)
		return (0);
	if (ft_append_str_m(ms, out, home) < 0)
		return (-1);
	(*i)++;
	return (1);
}

static int	check_dollar_ec(t_ms *ms, char *str, int *i, char **out)
{
	char	*ec;

	if (!ms)
		return (0);
	if (str[*i] != '$' || str[*i + 1] != '?')
		return (0);
	ec = ft_itoa(ms->e_c);
	if (!ec)
		return (-1);
	if (ft_append_str_m(ms, out, ec) < 0)
	{
		free(ec);
		return (-1);
	}
	free(ec);
	*i += 2;
	return (1);
}

static int	check_dollar_var(t_ms *ms, char *str, int *i, char **out)
{
	int		len;
	char	*name;
	char	*val;

	if (!ms || !ms->env)
		return (-1);
	len = 0;
	name = get_variable_name(ms, str + *i + 1, &len);
	if (!name || len == 0)
	{
		if (ft_append_char_m(ms, out, str[*i]) < 0)
			return (-1);
		(*i)++;
		return (1);
	}
	val = get_env_value(ms->env, name);
	if (!val)
		val = "";
	if (ft_append_str_m(ms, out, val) < 0)
		return (-1);
	*i += 1 + len;
	return (1);
}

int	check_dollar(t_ms *ms, char *str, int *i, char **out)
{
	int	ret;

	if (str[*i] != '$')
		return (0);
	if (str[*i + 1] == '\0'
		|| (str[*i + 1] != '?'
			&& !ft_isalnum(str[*i + 1])
			&& str[*i + 1] != '_'))
	{
		if (ft_append_char_m(ms, out, '$') < 0)
			return (-1);
		(*i)++;
		return (1);
	}
	ret = check_dollar_ec(ms, str, i, out);
	if (ret != 0)
		return (ret);
	return (check_dollar_var(ms, str, i, out));
}
