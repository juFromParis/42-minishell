/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 10:26:26 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 13:24:49 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../utils/utils.h"
#include "exec.h"
#include <sys/wait.h>

static int	handle_input_redir(t_ms *ms, t_node *node)
{
	int	saved_stdin;

	saved_stdin = dup(STDIN_FILENO);
	if (saved_stdin < 0)
		return (perror("dup"), ms->e_c = 1, 1);
	if (apply_redirs(node->redirs) != 0)
	{
		close(saved_stdin);
		return (ms->e_c = 1, 1);
	}
	if (dup2(saved_stdin, STDIN_FILENO) < 0)
	{
		close(saved_stdin);
		return (perror("dup2"), ms->e_c = 1, 1);
	}
	close(saved_stdin);
	return (ms->e_c = 0, 0);
}

static int	handle_output_redir(t_ms *ms, t_node *node)
{
	int	saved_stdout;

	saved_stdout = dup(STDOUT_FILENO);
	if (saved_stdout < 0)
		return (perror("dup"), ms->e_c = 1, 1);
	if (apply_redirs(node->redirs) != 0)
	{
		close(saved_stdout);
		return (ms->e_c = 1, 1);
	}
	if (dup2(saved_stdout, STDOUT_FILENO) < 0)
	{
		close(saved_stdout);
		return (perror("dup2"), ms->e_c = 1, 1);
	}
	close(saved_stdout);
	return (ms->e_c = 0, 0);
}

int	redir_only_input(t_ms *ms, t_node *node)
{
	if (!ms || !node || !node->redirs || !node->redirs->type)
		return (ms->e_c = 1, 1);
	if (!ft_strcmp(node->redirs->type, "<"))
		return (handle_input_redir(ms, node));
	else if (!ft_strcmp(node->redirs->type, ">")
		|| !ft_strcmp(node->redirs->type, ">>"))
		return (handle_output_redir(ms, node));
	return (1);
}

void	check_cmd_or_exit(t_ms *ms, t_node *node)
{
	(void)ms;
	if (!node->cmd || !node->cmd[0] || !node->cmd[0][0])
	{
		free_ms(ms);
		exit(1);
	}
}
