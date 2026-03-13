/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 10:51:30 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/04 14:48:20 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"
#include "env.h"

char	*get_variable_name(t_ms *ms, const char *str, int *len)
{
	int		i;
	char	*var_name;

	i = 0;
	if (!str || !str[0])
	{
		*len = 0;
		return (NULL);
	}
	if (str[i] == '?')
	{
		*len = 1;
		return (ft_strdup_m(ms, "?"));
	}
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	var_name = ft_strndup_m(ms, str, i);
	*len = i;
	return (var_name);
}

int	add_env(t_ms *ms, char *variable, char *value)
{
	t_env	*new_node;
	t_env	*current;

	new_node = ft_malloc(&ms->mlc, T_ENV, 1);
	if (!new_node)
		return (-1);
	new_node->variable = ft_strdup_m(ms, variable);
	if (!new_node->variable)
		return (-1);
	if (value)
	{
		new_node->value = ft_strdup_m(ms, value);
		if (!new_node->value)
			return (-1);
	}
	else
		new_node->value = NULL;
	new_node->next = NULL;
	if (!ms->env)
		return (ms->env = new_node, 0);
	current = ms->env;
	while (current->next)
		current = current->next;
	current->next = new_node;
	return (0);
}

int	set_env(t_ms *ms, char *variable, char *value)
{
	t_env	*current;
	int		var_len;

	if (!ms || !variable || !value)
		return (-1);
	current = ms->env;
	var_len = ft_strlen(variable);
	while (current)
	{
		if (ft_strncmp(current->variable, variable, var_len) == 0
			&& ft_strlen(current->variable) == var_len)
		{
			current->value = ft_strdup_m(ms, value);
			return (0);
		}
		current = current->next;
	}
	return (add_env(ms, variable, value));
}

int	remove_env(t_ms *ms, char *variable)
{
	t_env	*current;
	t_env	*prev;

	current = ms->env;
	prev = NULL;
	while (current)
	{
		if (ft_strncmp(current->variable, variable, ft_strlen(variable)) == 0)
		{
			if (prev)
				prev->next = current->next;
			else
				ms->env = current->next;
			return (0);
		}
		prev = current;
		current = current->next;
	}
	return (-1);
}

int	update_return_value_env(t_ms *ms, int return_value)
{
	char	*value_str;

	if (!ms)
		return (perror("invalid update_return_value_env arguments"), -1);
	value_str = ft_itoa_m(ms, return_value);
	if (!value_str)
		return (perror("ft_itoa_m"), -1);
	return (set_env(ms, "?", value_str));
}
