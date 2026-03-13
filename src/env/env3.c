/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 10:56:23 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/02 15:42:43 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"
#include "env.h"

char	*get_env_value(t_env *env_list, char *variable)
{
	t_env	*current;
	int		var_len;

	current = env_list;
	if (!env_list || !variable)
		return (perror("invalid get_env_value arguments"), NULL);
	var_len = ft_strlen(variable);
	while (current)
	{
		if (ft_strlen(current->variable) == var_len && ft_strncmp(variable,
				current->variable, var_len) == 0)
			return (current->value);
		current = current->next;
	}
	return (NULL);
}

int	env_var_exists(t_env *env_list, char *variable)
{
	t_env	*current;
	int		var_len;

	current = env_list;
	if (!env_list || !variable)
		return (0);
	var_len = ft_strlen(variable);
	while (current)
	{
		if (ft_strlen(current->variable) == var_len && ft_strncmp(variable,
				current->variable, var_len) == 0)
			return (1);
		current = current->next;
	}
	return (0);
}

void	add_or_set(t_ms *ms, char *key, char *value)
{
	if (!env_var_exists(ms->env, key))
		add_env(ms, key, value);
	else
		set_env(ms, key, value);
}

void	free_env(t_env *env_list)
{
	t_env	*tmp;

	if (!env_list)
		return ;
	while (env_list)
	{
		tmp = env_list;
		env_list = env_list->next;
		free(tmp->variable);
		free(tmp->value);
		free(tmp);
	}
}
