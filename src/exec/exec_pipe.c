/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:48:17 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/11 17:25:59 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "exec.h"
#include <sys/wait.h>

static int	execute_pipe_left(t_ms *ms, t_node *node, int *pipefd)
{
	pid_t	pid;

	if (!node || !ms || !ms->env || !pipefd)
		return (perror("Invalid arguments to execute_pipe_left"), -1);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
	{
		if (close(pipefd[0]) == -1)
			perror("close");
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			perror("dup2");
		if (close(pipefd[1]) == -1)
			perror("close");
		execute_ast(ms, node->left);
		free_ms(ms);
		exit(ms->e_c);
	}
	return (pid);
}

static int	execute_pipe_right(t_ms *ms, t_node *node, int *pipefd)
{
	pid_t	pid;

	if (!node || !ms || !ms->env || !pipefd)
		return (perror("Invalid arguments to execute_pipe_right"), -1);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
	{
		if (close(pipefd[1]) == -1)
			perror("close");
		if (dup2(pipefd[0], STDIN_FILENO) == -1)
			perror("dup2");
		if (close(pipefd[0]) == -1)
			perror("close");
		execute_ast(ms, node->right);
		free_ms(ms);
		exit(ms->e_c);
	}
	return (pid);
}

static int	wait_pipe_children(t_ms *ms, pid_t pid1, pid_t pid2,
	int *status_right)
{
	sig_start(SIGINT, sigint_exec);
	sig_start(SIGQUIT, sigquit_ignore);
	if (waitpid(pid1, NULL, 0) == -1)
		perror("waitpid");
	if (waitpid(pid2, status_right, 0) == -1)
		perror("waitpid");
	sig_start(SIGINT, sigint_prompt);
	sig_start(SIGQUIT, sigquit_ignore);
	if (WIFEXITED(*status_right))
		return (ms->e_c = WEXITSTATUS(*status_right), ms->e_c);
	if (WIFSIGNALED(*status_right))
		return (ms->e_c = 128 + WTERMSIG(*status_right), ms->e_c);
	return (ms->e_c = 1, 1);
}

int	execute_pipe_node(t_ms *ms, t_node *node)
{
	int		pipefd[2];
	int		status_right;
	pid_t	pid1;
	pid_t	pid2;

	if (!node || !ms || !ms->env || pipe(pipefd) == -1)
		return (perror("Invalid arguments or pipe error"), ms->e_c = 1, 1);
	pid1 = execute_pipe_left(ms, node, pipefd);
	if (pid1 == -1)
		return (ms->e_c = 1, 1);
	pid2 = execute_pipe_right(ms, node, pipefd);
	if (pid2 == -1)
		return (ms->e_c = 1, 1);
	if (close(pipefd[0]) == -1 || close(pipefd[1]) == -1)
		perror("close");
	sig_start(SIGINT, sigint_exec);
	sig_start(SIGQUIT, sigquit_ignore);
	return (wait_pipe_children(ms, pid1, pid2, &status_right));
}
