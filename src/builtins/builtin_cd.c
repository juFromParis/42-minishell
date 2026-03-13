/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 15:22:20 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/12 10:35:00 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../env/env.h"
#include "../inc/minishell.h"
#include "builtins.h"
#include <errno.h>

int	resolve_dotdot_process_parts(char **parts, int *count, int i)
{
	if (parts[i][0] == '\0')
		return (i + 1);
	if (ft_strcmp(parts[i], ".") == 0)
		return (i + 1);
	if (ft_strcmp(parts[i], "..") == 0)
	{
		if (*count > 0)
			(*count)--;
		return (i + 1);
	}
	parts[*count] = parts[i];
	(*count)++;
	return (i + 1);
}

char	*resolve_dotdot_append_part(char *result, const char *part,
		int add_slash)
{
	char	*tmp;

	tmp = ft_strjoin(result, part);
	free(result);
	if (!tmp)
		return (NULL);
	if (add_slash)
	{
		result = ft_strjoin(tmp, "/");
		free(tmp);
		return (result);
	}
	return (tmp);
}

char	*resolve_dotdot_build_result(char **parts, int count)
{
	char	*result;
	int		i;

	result = ft_strdup("/");
	if (!result)
		return (NULL);
	i = 0;
	while (i < count)
	{
		result = resolve_dotdot_append_part(result, parts[i], i + 1 < count);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}

char	*resolve_dotdot(const char *path)
{
	char	**parts;
	char	*result;
	int		i;
	int		count;

	if (!path || path[0] == '\0')
		return (ft_strdup("/"));
	parts = ft_split(path, '/');
	if (!parts)
		return (NULL);
	count = 0;
	i = 0;
	while (parts[i])
		i = resolve_dotdot_process_parts(parts, &count, i);
	parts[count] = NULL;
	result = resolve_dotdot_build_result(parts, count);
	free_array(parts);
	if (!result || ft_strlen(result) == 0)
	{
		free(result);
		return (ft_strdup("/"));
	}
	return (result);
}

char	*cd_resolve_path(t_node *node, t_env *env)
{
	char	*path;

	path = NULL;
	if (!node->cmd[1])
	{
		path = get_env_value(env, "HOME");
		if (!path)
		{
			ft_putendl_fd(EP "cd: HOME not set", 2);
			return (NULL);
		}
	}
	else if (ft_strncmp(node->cmd[1], "-", 2) == 0)
	{
		path = get_env_value(env, "OLDPWD");
		if (!path)
		{
			ft_putendl_fd(EP "cd: OLDPWD not set", 2);
			return (NULL);
		}
		ft_putendl_fd(path, 1);
	}
	else
		path = resolve_folder_path(node);
	return (path);
}
