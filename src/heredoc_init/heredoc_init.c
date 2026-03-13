/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 10:18:42 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/12 10:43:51 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include <sys/wait.h>

static void	heredoc_child_redir(t_ms *ms, t_redir *r, int fd_write)
{
	char	*line;

	hd_setup_child_signals();
	while (1)
	{
		line = readline("> ");
		if (!hd_handle_line(r, fd_write, line))
		{
			ms->e_c = 130;
			exit(0);
		}
	}
}

int	heredoc_pipe(t_ms *ms, t_redir *r, int fd[2], pid_t *pid)
{
	int	status;

	status = 0;
	if (pipe(fd) == -1)
		return (-1);
	hd_parent_signals();
	*pid = fork();
	if (*pid == 0)
	{
		close(fd[0]);
		heredoc_child_redir(ms, r, fd[1]);
		close(fd[1]);
		free_ms(ms);
		exit(0);
	}
	if (*pid < 0)
		return (hd_restore_signals(), close(fd[0]), close(fd[1]), 1);
	close(fd[1]);
	if (WIFEXITED(status))
		return (ms->e_c = WEXITSTATUS(status), ms->e_c);
	if (WIFSIGNALED(status))
		return (ms->e_c = 128 + WTERMSIG(status), ms->e_c);
	return (ms->e_c = 1, 1);
}

static int	handle_one_heredoc(t_ms *ms, t_redir *r)
{
	int		interrupted;
	char	*content;
	char	*tracked;

	r->content = NULL;
	content = collect_one_heredoc(ms, r, &interrupted);
	if (interrupted)
		return (ms->e_c = 130, 1);
	if (!content)
		return (1);
	tracked = ft_strdup_m(ms, content);
	free(content);
	if (!tracked)
		return (1);
	r->content = tracked;
	return (0);
}

static int	handle_heredocs_in_redirs(t_ms *ms, t_node *node)
{
	t_redir	*r;

	if (!ms || !node || !node->redirs)
		return (0);
	r = node->redirs;
	while (r)
	{
		if (r->type && !ft_strcmp(r->type, "<<"))
		{
			if (handle_one_heredoc(ms, r))
				return (1);
		}
		r = r->next;
	}
	return (0);
}

int	heredoc_init(t_ms *ms, t_node *node)
{
	if (!ms || !node)
		return (0);
	sig_start(SIGINT, close_heredoc_fd);
	if (handle_heredocs_in_redirs(ms, node))
	{
		sig_start(SIGINT, sigint_prompt);
		return (1);
	}
	sig_start(SIGINT, sigint_prompt);
	if (heredoc_init(ms, node->left))
	{
		sig_start(SIGINT, sigint_prompt);
		return (1);
	}
	if (heredoc_init(ms, node->right))
	{
		sig_start(SIGINT, sigint_prompt);
		return (1);
	}
	return (0);
}
