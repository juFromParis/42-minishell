/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 14:30:56 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 16:36:53 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../inc/minishell.h"
#include "../utils/utils.h"
#include "exec.h"
#include <sys/stat.h>
#include <sys/wait.h>

static int	check_is_dir(t_ms *ms, char *path, t_node *node)
{
	if (is_dir(path) && ft_strchr(node->cmd[0], '/'))
	{
		return_b_error(NULL, node->cmd[0], "Is a directory", 0);
		ms->e_c = 126;
		return (1);
	}
	return (0);
}

static int	check_errors(t_ms *ms, char *path, t_node *node)
{
	if (access(path, F_OK) < 0)
	{
		if (ft_strchr(node->cmd[0], '/'))
			return_b_error(NULL, node->cmd[0], "No such file or directory", 0);
		else
			return_b_error(NULL, node->cmd[0], "command not found", 0);
		ms->e_c = 127;
		return (1);
	}
	if (check_is_dir(ms, path, node))
		return (1);
	if (access(path, X_OK) < 0)
	{
		return_b_error(NULL, node->cmd[0], "Permission denied", 0);
		ms->e_c = 126;
		return (1);
	}
	return (0);
}

static int	exec_path_checks(t_ms *ms, char *path, t_node *node)
{
	int	ret;

	if (check_errors(ms, path, node))
	{
		free(path);
		return (ms->e_c);
	}
	ret = exec_command(ms, path, node);
	free(path);
	ms->e_c = ret;
	return (ms->e_c);
}

int	execute_command_node(t_ms *ms, t_node *node)
{
	char	*path;
	int		ret;

	if (!ms || !node || !node->cmd || !ms->env)
		return (ms->e_c = -1, ms->e_c);
	if (!node->cmd[0][0])
	{
		if (!node->cmd_q || node->cmd_q[0] == 0)
			return (ms->e_c = 0, ms->e_c);
		return (return_b_error(NULL, node->cmd[0], "command not found", 0),
			ms->e_c = 127, ms->e_c);
	}
	if (is_builtin_command(node->cmd[0]))
	{
		ret = execute_builtin_command(ms, node);
		if (ret == 6 || ret == 7)
			return (ret);
		return (ms->e_c = ret, ms->e_c);
	}
	path = resolve_path(node->cmd[0], ms->env);
	if (!path)
		return (return_b_error(NULL, node->cmd[0], "command not found", 0),
			ms->e_c = 127, ms->e_c);
	return (exec_path_checks(ms, path, node));
}
