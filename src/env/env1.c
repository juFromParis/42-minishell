/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env1.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 11:36:36 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/04 14:47:43 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"
#include "env.h"

t_env	*create_empty_env(t_ms *ms)
{
	t_env	*head;
	char	*cwd;

	head = ft_malloc(&ms->mlc, T_ENV, 1);
	if (!head)
		return (NULL);
	head->variable = ft_strdup_m(ms, "PWD");
	cwd = getcwd(NULL, 0);
	if (!cwd)
		head->value = NULL;
	else
	{
		head->value = ft_strdup_m(ms, cwd);
		free(cwd);
	}
	head->next = NULL;
	ms->env = head;
	add_env(ms, "SHLVL", "1");
	add_env(ms, "_", "/usr/bin/env");
	return (ms->env);
}

t_env	*parse_env(t_ms *ms, char *envp[])
{
	int		i;
	char	*equal_sign;

	i = 0;
	if (!ms || !envp)
		return (perror("invalid parse_env arguments"), NULL);
	ms->env = NULL;
	while (envp && envp[i])
	{
		equal_sign = ft_strchr(envp[i], '=');
		if (equal_sign)
		{
			*equal_sign = '\0';
			if (add_env(ms, envp[i], equal_sign + 1) == -1)
			{
				*equal_sign = '=';
				return (NULL);
			}
			*equal_sign = '=';
		}
		i++;
	}
	if (!ms->env)
		return (create_empty_env(ms));
	return (ms->env);
}

static char	**init_envp_array(t_env *env)
{
	t_env	*current;
	size_t	size;
	char	**envp_array;

	size = 0;
	current = env;
	if (!env)
		return (perror("invalid init_envp_array arguments"), NULL);
	while (current)
	{
		size++;
		current = current->next;
	}
	envp_array = malloc(sizeof(char *) * (size + 1));
	if (!envp_array)
		return (perror("malloc failed"), NULL);
	envp_array[size] = NULL;
	return (envp_array);
}

static char	*build_env_entry(t_env *entry)
{
	size_t	len;
	size_t	varlen;
	char	*str;

	if (!entry || !entry->variable)
		return (perror("invalid build_env_entry arguments"), NULL);
	if (!entry->value)
		return (NULL);
	varlen = ft_strlen(entry->variable);
	len = varlen + ft_strlen(entry->value) + 2;
	str = malloc(len);
	if (!str)
		return (perror("malloc failed"), NULL);
	ft_strcpy(str, entry->variable);
	str[varlen] = '=';
	ft_strcpy(str + varlen + 1, entry->value);
	return (str);
}

char	**to_envp(t_env *env)
{
	char	**envp_array;
	t_env	*current;
	size_t	i;

	envp_array = init_envp_array(env);
	if (!envp_array)
		return (NULL);
	current = env;
	i = 0;
	while (current)
	{
		envp_array[i] = build_env_entry(current);
		if (envp_array[i])
			i++;
		current = current->next;
	}
	envp_array[i] = NULL;
	return (envp_array);
}
