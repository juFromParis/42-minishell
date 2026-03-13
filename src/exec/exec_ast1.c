/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_ast1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 18:41:27 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/11 13:25:14 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "../expansion/expansion.h"
#include "../utils/utils.h"
#include "exec.h"
#include <fcntl.h>

char	*resolve_path(char *cmd, t_env *env)
{
	char	*path;
	char	**paths;
	char	*result;

	if (!cmd || cmd[0] == 0 || !env)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path = get_env_value(env, "PATH");
	if (!path)
		return (NULL);
	paths = ft_split(path, ':');
	if (!paths)
		return (NULL);
	result = find_executable_in_paths(paths, cmd);
	free_array(paths);
	return (result);
}

static int	execute_ast_by_type(t_ms *ms, t_node *node)
{
	if (node->type == N_CMD)
		return (execute_command_node(ms, node));
	if (node->type == N_SUB)
		return (execute_ast(ms, node->left));
	if (node->type == N_PIPE)
		return (execute_pipe_node(ms, node));
	if (node->type == N_AND)
		return (execute_and_node(ms, node));
	if (node->type == N_OR)
		return (execute_or_node(ms, node));
	return (0);
}

static int	execute_with_redirs(t_ms *ms, t_node *node)
{
	int	saved_stdin;
	int	saved_stdout;
	int	status;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	if (saved_stdin < 0 || saved_stdout < 0)
		return (perror("dup"), ms->e_c = 1, 1);
	if (apply_redirs(node->redirs) != 0)
	{
		dup2(saved_stdin, STDIN_FILENO);
		dup2(saved_stdout, STDOUT_FILENO);
		close(saved_stdin);
		close(saved_stdout);
		ms->e_c = 1;
		return (1);
	}
	status = execute_ast_by_type(ms, node);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return (status);
}

int	execute_ast(t_ms *ms, t_node *node)
{
	if (!ms || !node || !ms->env)
	{
		perror("Invalid arguments to execute_ast");
		return (-1);
	}
	if (expand_node(ms, node) < 0)
	{
		ms->e_c = 1;
		return (1);
	}
	if (node->type == N_CMD)
	{
		if (node->redirs)
			return (execute_redir_node(ms, node));
		return (execute_command_node(ms, node));
	}
	if (node->redirs)
	{
		return (execute_with_redirs(ms, node));
	}
	return (execute_ast_by_type(ms, node));
}
