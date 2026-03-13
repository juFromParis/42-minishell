/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:54:27 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 14:54:50 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../utils/utils.h"
#include "exec.h"
#include <sys/stat.h>
#include <sys/wait.h>

static int	exec_command_status(t_ms *ms, pid_t pid, int *status)
{
	sig_start(SIGINT, sigint_exec);
	sig_start(SIGQUIT, sigquit_ignore);
	if (waitpid(pid, status, 0) == -1)
	{
		perror("waitpid");
		ms->e_c = 1;
		sig_start(SIGINT, sigint_prompt);
		sig_start(SIGQUIT, sigquit_ignore);
		return (ms->e_c);
	}
	sig_start(SIGINT, sigint_prompt);
	sig_start(SIGQUIT, sigquit_ignore);
	return (handle_wait_status(ms, *status));
}

static void	exec_child(t_ms *ms, char *pathname, t_node *node)
{
	char	**envp;
	int		exit_code;
	char	*msg;

	sig_execve();
	envp = to_envp(ms->env);
	if (!envp)
		_exit(1);
	execve(pathname, node->cmd, envp);
	if (errno == ENOENT)
		msg = "No such file or directory";
	else if (errno == EACCES)
		msg = "Permission denied";
	else if (errno == EISDIR)
		msg = "Is a directory";
	else
		msg = "command not found";
	if (errno == EACCES || errno == EISDIR)
		exit_code = 126;
	else
		exit_code = 127;
	return_b_error(NULL, node->cmd[0], msg, 0);
	_exit(exit_code);
}

static int	exec_parent(t_ms *ms, pid_t pid, int *status)
{
	sig_start(SIGINT, sigint_exec);
	sig_start(SIGQUIT, sigquit_ignore);
	return (exec_command_status(ms, pid, status));
}

int	exec_command(t_ms *ms, char *pathname, t_node *node)
{
	pid_t	pid;
	int		status;

	if (!ms || !pathname || !node || !node->cmd || !node->cmd[0] || !ms->env)
		return (perror("exec_command: Invalid arguments\n"), ms->e_c = 1, -1);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), ms->e_c = 1, -1);
	if (pid == 0)
		exec_child(ms, pathname, node);
	return (exec_parent(ms, pid, &status));
}

int	is_dir(const char *path)
{
	struct stat	sb;

	if (lstat(path, &sb) == -1)
		return (0);
	return (S_ISDIR(sb.st_mode));
}
