/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtins1.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 15:10:02 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/04 14:39:22 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../exec/exec.h"
#include "builtins.h"

int	return_b_error(char *type, char *value, char *error, int exp)
{
	if (!error)
		return (0);
	ft_putstr_fd(EP, 2);
	if (type)
	{
		ft_putstr_fd(type, 2);
		ft_putstr_fd(": ", 2);
	}
	if (value)
	{
		if (exp == 1)
			ft_putstr_fd("`", 2);
		ft_putstr_fd(value, 2);
		if (exp == 1)
			ft_putstr_fd("'", 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putendl_fd(error, 2);
	return (1);
}

int	is_builtin_command(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	if (ft_strcmp(cmd, "env") == 0)
		return (1);
	if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	if (ft_strcmp(cmd, "export") == 0)
		return (1);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	return (0);
}

int	execute_builtin_command(t_ms *ms, t_node *node)
{
	char	*cmd;

	cmd = NULL;
	if (!ms || !node || !node->cmd || !node->cmd[0] || !ms->env)
		return (perror("execute_builtin_command: Invalid arguments\n"), -1);
	cmd = node->cmd[0];
	if (ft_strcmp(cmd, "cd") == 0)
		return (builtin_cd(ms, node));
	if (ft_strcmp(cmd, "echo") == 0)
		return (builtin_echo(ms, node));
	if (ft_strcmp(cmd, "env") == 0)
		return (builtin_env(ms));
	if (ft_strcmp(cmd, "exit") == 0)
		return (builtin_exit(ms, node));
	if (ft_strcmp(cmd, "export") == 0)
		return (builtin_export(ms, node));
	if (ft_strcmp(cmd, "pwd") == 0)
		return (builtin_pwd(ms));
	if (ft_strcmp(cmd, "unset") == 0)
		return (builtin_unset(ms, node));
	return (perror("execute_builtin_command: Unknown builtin command\n"), -1);
}
