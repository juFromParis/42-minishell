/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 10:52:01 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 13:24:55 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

char	*collect_one_heredoc(t_ms *ms, t_redir *r, int *interrupted)
{
	int		fd[2];
	int		status;
	pid_t	pid;
	char	*content;

	*interrupted = 0;
	if (heredoc_pipe(ms, r, fd, &pid) == -1)
		return (NULL);
	set_heredoc_fd(fd[0]);
	waitpid(pid, &status, 0);
	hd_restore_signals();
	if (hd_interrupted(status))
	{
		close(fd[0]);
		set_heredoc_fd(-1);
		*interrupted = 1;
		return (NULL);
	}
	content = read_all_fd(fd[0]);
	close(fd[0]);
	set_heredoc_fd(-1);
	return (content);
}

char	*read_all_fd(int fd)
{
	char	buf[1025];
	char	*res;
	char	*tmp;
	ssize_t	n;

	res = ft_strdup("");
	if (!res)
		return (NULL);
	n = read(fd, buf, 1024);
	while (n > 0)
	{
		buf[n] = '\0';
		tmp = res;
		res = ft_strjoin(res, buf);
		free(tmp);
		if (!res)
			return (NULL);
		n = read(fd, buf, 1024);
	}
	return (res);
}

int	hd_interrupted(int status)
{
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		return (1);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
		return (1);
	return (0);
}

void	hd_parent_signals(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

void	hd_restore_signals(void)
{
	sig_start(SIGINT, sigint_prompt);
	sig_start(SIGQUIT, sigquit_ignore);
}
