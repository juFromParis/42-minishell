/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 10:26:26 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 16:37:55 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../inc/minishell.h"
#include "../utils/utils.h"
#include "exec.h"
#include <sys/wait.h>

static void	redir_child_exec(t_ms *ms, t_node *node, char **cmd)
{
	char	*path;
	char	**envp;

	apply_redirs_or_exit(ms, node);
	check_cmd_or_exit(ms, node);
	path = resolve_path(cmd[0], ms->env);
	if (!path)
	{
		free_ms(ms);
		ft_putstr_fd(EP, 2);
		ft_putstr_fd(cmd[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		exit(127);
	}
	envp = to_envp(ms->env);
	execute_or_exit(path, node, envp);
}

static int	wait_redir_child(t_ms *ms, pid_t pid, int status)
{
	sig_start(SIGINT, sigint_exec);
	sig_start(SIGQUIT, sigquit_ignore);
	if (waitpid(pid, &status, 0) < 0)
		return (perror("waitpid"), ms->e_c = 1, 1);
	sig_start(SIGINT, sigint_prompt);
	sig_start(SIGQUIT, sigquit_ignore);
	if (WIFEXITED(status))
		return (ms->e_c = WEXITSTATUS(status), ms->e_c);
	if (WIFSIGNALED(status))
		return (ms->e_c = 128 + WTERMSIG(status), ms->e_c);
	return (ms->e_c = 1, 1);
}

int	execute_redir_node(t_ms *ms, t_node *node)
{
	pid_t	pid;
	char	**cmd;

	if (!ms || !node || !ms->env)
		return (perror("execute_redir_node: invalid args"), ms->e_c = 1, 1);
	cmd = node->cmd;
	if (!cmd || !cmd[0])
		return (redir_only_input(ms, node));
	if (!cmd[0][0])
	{
		if (redir_only_input(ms, node) != 0)
			return (ms->e_c);
		if (!node->cmd_q || node->cmd_q[0] == 0)
			return (ms->e_c = 0, ms->e_c);
		return (return_b_error(NULL, cmd[0], "command not found", 0),
			ms->e_c = 127, ms->e_c);
	}
	if (cmd && cmd[0] && is_builtin_command(node->cmd[0]))
		return (ms->e_c = execute_builtin_with_redir(ms, node), ms->e_c);
	pid = fork();
	if (pid < 0)
		return (perror("fork"), ms->e_c = 1, 1);
	if (pid == 0)
		redir_child_exec(ms, node, cmd);
	return (wait_redir_child(ms, pid, 0));
}

void	apply_redirs_or_exit(t_ms *ms, t_node *node)
{
	(void)ms;
	if (apply_redirs(node->redirs) != 0)
	{
		free_ms(ms);
		exit(1);
	}
}

void	execute_or_exit(char *path, t_node *node, char **envp)
{
	if (execve(path, node->cmd, envp) < 0)
	{
		free(path);
		free_array(envp);
		ft_putstr_fd(EP, 2);
		ft_putstr_fd(node->cmd[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		exit(127);
	}
}
