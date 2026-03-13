/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir_type.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 13:11:15 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/10 15:44:53 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../inc/minishell.h"
#include "../utils/utils.h"
#include "exec.h"
#include <fcntl.h>
#include <unistd.h>

static int	redir_in(t_redir *r, int *fd)
{
	if (!r->file)
		return (perror("redir < missing file"), -1);
	if (access(r->file, R_OK) != 0)
		return (perror(r->file), -1);
	*fd = open(r->file, O_RDONLY);
	if (*fd < 0)
		return (perror(r->file), -1);
	if (dup2(*fd, STDIN_FILENO) < 0)
		return (close(*fd), perror("dup2"), -1);
	close(*fd);
	return (0);
}

static int	redir_heredoc(t_redir *r, int p[2])
{
	if (!r->content)
		return (perror("heredoc content NULL"), -1);
	if (pipe(p) < 0)
		return (perror("pipe"), -1);
	write(p[1], r->content, ft_strlen(r->content));
	close(p[1]);
	if (dup2(p[0], STDIN_FILENO) < 0)
		return (close(p[0]), perror("dup2"), -1);
	close(p[0]);
	return (0);
}

static int	redir_out(t_redir *r, int flags, int *fd)
{
	if (!r->file)
		return (perror("redir > missing file"), -1);
	if (check_redir_out_permissions(r->file) != 0)
		return (perror(r->file), -1);
	*fd = open(r->file, flags, 0644);
	if (*fd < 0)
		return (perror(r->file), -1);
	if (dup2(*fd, STDOUT_FILENO) < 0)
		return (close(*fd), perror("dup2"), -1);
	close(*fd);
	return (0);
}

int	apply_redirs(t_redir *r)
{
	int	fd;
	int	p[2];

	while (r)
	{
		if (r->type && !ft_strcmp(r->type, "<") && redir_in(r, &fd))
			return (-1);
		else if (r->type && !ft_strcmp(r->type, "<<") && redir_heredoc(r, p))
			return (-1);
		else if (r->type && !ft_strcmp(r->type, ">") && redir_out(r,
				O_WRONLY | O_CREAT | O_TRUNC, &fd))
			return (-1);
		else if (r->type && !ft_strcmp(r->type, ">>") && redir_out(r,
				O_WRONLY | O_CREAT | O_APPEND, &fd))
			return (-1);
		r = r->next;
	}
	return (0);
}

int	execute_builtin_with_redir(t_ms *ms, t_node *node)
{
	int	saved_stdin;
	int	saved_stdout;
	int	res;

	if (!ms || !node)
		return (1);
	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	if (apply_redirs(node->redirs) != 0)
	{
		dup2(saved_stdin, STDIN_FILENO);
		dup2(saved_stdout, STDOUT_FILENO);
		close(saved_stdin);
		close(saved_stdout);
		return (1);
	}
	res = execute_builtin_command(ms, node);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return (res);
}
