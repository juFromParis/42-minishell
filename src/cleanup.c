/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 11:20:00 by vtaniga          #+#    #+#             */
/*   Updated: 2026/02/27 14:00:00 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include <readline/history.h>
#include <readline/readline.h>

int		g_heredoc_fd = -1;

void	set_heredoc_fd(int fd)
{
	g_heredoc_fd = fd;
}

void	cleanup_heredoc_fd(void)
{
	if (g_heredoc_fd >= 0)
	{
		close(g_heredoc_fd);
		g_heredoc_fd = -1;
	}
}

void	cleanup_readline(void)
{
	rl_clear_history();
}
