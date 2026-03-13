/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 10:21:53 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/12 10:22:50 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../env/env.h"
#include "../inc/minishell.h"
#include "builtins.h"
#include <errno.h>

int	cd_handle_absolute_path(char *path, char **resolved_path)
{
	*resolved_path = resolve_dotdot(path);
	if (!*resolved_path)
		return (1);
	return (0);
}

int	cd_build_combined_path(t_ms *ms, char **combined)
{
	char	*logical_pwd;
	char	*fallback;

	logical_pwd = get_env_value(ms->env, "PWD");
	if (!logical_pwd)
	{
		fallback = getcwd(NULL, 0);
		if (!fallback)
			return (1);
		*combined = ft_strjoin(fallback, "/");
		free(fallback);
	}
	else
		*combined = ft_strjoin(logical_pwd, "/");
	return (!*combined);
}

int	cd_handle_relative_path(t_ms *ms, char *path, char **resolved_path)
{
	char	*combined;
	char	*temp;

	if (cd_build_combined_path(ms, &combined))
		return (1);
	temp = ft_strjoin(combined, path);
	free(combined);
	if (!temp)
		return (1);
	*resolved_path = resolve_dotdot(temp);
	free(temp);
	if (!*resolved_path)
		return (1);
	return (0);
}

int	cd_change_directory(t_ms *ms, char *resolved_path)
{
	if (chdir(resolved_path) == -1)
	{
		return_b_error("cd", resolved_path, "No such file or directory", 0);
		return (1);
	}
	set_env(ms, "OLDPWD", get_env_value(ms->env, "PWD"));
	set_env(ms, "PWD", resolved_path);
	return (0);
}

int	builtin_cd(t_ms *ms, t_node *node)
{
	char	*path;
	char	*resolved_path;

	errno = 0;
	if (!ms || !node || !node->cmd || !ms->env)
		return (1);
	if (ft_arrlen(node->cmd) > 2)
		return (ft_putendl_fd(EP "cd: too many arguments", 2), ms->e_c = 1, 1);
	path = cd_resolve_path(node, ms->env);
	if (!path)
		return (ms->e_c = 1, 1);
	if (path[0] == '/')
	{
		if (cd_handle_absolute_path(path, &resolved_path))
			return (ms->e_c = 1, 1);
	}
	else
	{
		if (cd_handle_relative_path(ms, path, &resolved_path))
			return (ms->e_c = 1, 1);
	}
	if (cd_change_directory(ms, resolved_path))
		return (free(resolved_path), ms->e_c = 1, 1);
	return (free(resolved_path), ms->e_c = 0, 0);
}
