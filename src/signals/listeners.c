/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   listeners.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 21:28:36 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 15:00:47 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../env/env.h"
#include "../inc/minishell.h"

void	sig_start(int signum, void (*handler)(int))
{
	struct sigaction	sig;

	sig.sa_handler = handler;
	sigemptyset(&sig.sa_mask);
	sig.sa_flags = SA_RESTART;
	sigaction(signum, &sig, NULL);
}

void	sigint_prompt(int sig)
{
	(void)sig;
	g_sig = 130;
	if (!isatty(STDIN_FILENO))
		return ;
	write(1, "^C\n", 3);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	sigint_exec(int sig)
{
	(void)sig;
	g_sig = 130;
	if (!isatty(STDIN_FILENO))
		return ;
	write(1, "^C\n", 3);
}

void	sigquit_ignore(int sig)
{
	(void)sig;
}

int	handle_wait_status(t_ms *ms, int status)
{
	if (WIFEXITED(status))
	{
		ms->e_c = WEXITSTATUS(status);
		return (ms->e_c);
	}
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT && isatty(STDIN_FILENO))
		{
			if (WCOREDUMP(status))
				ft_putendl_fd("^\\Quit (core dumped)", 2);
		}
		ms->e_c = 128 + WTERMSIG(status);
		return (ms->e_c);
	}
	ms->e_c = 1;
	return (ms->e_c);
}
