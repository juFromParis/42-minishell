/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 11:39:55 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 14:40:03 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "builtins.h"

int	is_valid_var_name(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	if (!(ft_isalpha(str[0]) || str[0] == '_'))
		return (0);
	i = 1;
	while (str[i])
	{
		if (!(ft_isalnum(str[i]) || str[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}

static int	be_return(t_ms *ms, char *key, char *value, int ec)
{
	if (key)
		free(key);
	if (value)
		free(value);
	ms->e_c = ec;
	return (ec);
}

static int	builtin_export_env(t_ms *ms, char *arg)
{
	char	*eq;
	char	*key;
	char	*value;

	if (!ms || !ms->env || !arg)
		return (1);
	eq = ft_strchr(arg, '=');
	if (!eq)
		return (1);
	key = ft_substr(arg, 0, eq - arg);
	if (!key || !is_valid_var_name(key))
	{
		return_b_error("export", arg, "not a valid identifier", 1);
		return (be_return(ms, key, NULL, 1));
	}
	value = ft_strdup(eq + 1);
	if (!value)
		return (be_return(ms, key, NULL, 1));
	add_or_set(ms, key, value);
	return (be_return(ms, key, value, 0));
}

static int	export_one_arg(t_ms *ms, char *arg)
{
	if (!ms || !ms->env || !arg)
		return (1);
	if (ft_strchr(arg, '='))
		return (builtin_export_env(ms, arg));
	if (!is_valid_var_name(arg))
	{
		return_b_error("export", arg, "not a valid identifier", 1);
		ms->e_c = 1;
		return (ms->e_c);
	}
	if (!env_var_exists(ms->env, arg))
		add_env(ms, arg, NULL);
	ms->e_c = 0;
	return (ms->e_c);
}

int	builtin_export(t_ms *ms, t_node *node)
{
	int	i;

	if (!ms || !node || !node->cmd || !ms->env)
		return (1);
	i = 1;
	if (!node->cmd[1])
		print_export_list(ms->env);
	else
	{
		while (node->cmd[i])
		{
			if (export_one_arg(ms, node->cmd[i]) != 0)
				return (ms->e_c);
			i++;
		}
	}
	ms->e_c = 0;
	return (ms->e_c);
}
