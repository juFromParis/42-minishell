/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:21:08 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/12 10:43:45 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

void	close_heredoc_fd(int sig)
{
	(void)sig;
	cleanup_heredoc_fd();
	sig_start(SIGINT, sigint_prompt);
}

static void	hd_sigint_child(int sig)
{
	(void)sig;
	write(1, "^C\n", 3);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_cleanup_after_signal();
	exit(130);
}

void	hd_setup_child_signals(void)
{
	struct sigaction	sa;

	rl_catch_signals = 0;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = hd_sigint_child;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
}

int	hd_handle_line(t_redir *r, int fd_write, char *line)
{
	if (!line)
	{
		if (r && r->delimiter)
		{
			ft_putstr_fd(EP "warning: here-document", 2);
			ft_putstr_fd(" delimited by end-of-file (wanted `", 2);
			ft_putstr_fd(r->delimiter, 2);
			ft_putendl_fd("')", 2);
		}
		close(fd_write);
		return (0);
	}
	if (r->delimiter && !ft_strcmp(line, r->delimiter))
	{
		free(line);
		close(fd_write);
		return (0);
	}
	write(fd_write, line, ft_strlen(line));
	write(fd_write, "\n", 1);
	free(line);
	return (1);
}
