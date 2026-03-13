/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 10:09:21 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 14:37:51 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "./env/env.h"
#include "./exec/exec.h"
#include "./expansion/expansion.h"
#include "init.h"
#include <readline/readline.h>
#include <unistd.h>

volatile sig_atomic_t	g_sig = 0;

static int	start_exec(t_ms *ms, char *input)
{
	int	ret;

	if (g_sig != 0)
		return (0);
	if (!heredoc_init(ms, ms->ast))
	{
		ret = execute_ast(ms, ms->ast);
		g_sig = 0;
		if (ret == 7)
		{
			free(input);
			free_all(&ms->mlc_tmp);
			return (1);
		}
	}
	return (0);
}

static char	*start_shell(t_ms *ms, char *input)
{
	t_token	*token;
	char	*next;

	ms->mlc_tmp = NULL;
	ms->ast = NULL;
	if (!input)
		return (NULL);
	if (g_sig)
	{
		ms->e_c = g_sig;
		g_sig = 0;
	}
	input = process_line_splitting(input);
	token = lexer(ms, input);
	if (!token)
		return (ms->e_c = 1, free(input), free_all(&ms->mlc_tmp), rl_or_gnl());
	if (is_syntax_error(token))
		return (ms->e_c = 2, free(input), free_all(&ms->mlc_tmp), rl_or_gnl());
	ms->ast = parse(ms, token);
	if (!ms->ast)
		return (free(input), free_all(&ms->mlc_tmp), rl_or_gnl());
	if (start_exec(ms, input))
		return (NULL);
	return (free(input), free_all(&ms->mlc_tmp), next = rl_or_gnl(), next);
}

int	main(int argc, char **argv, char **envp_raw)
{
	t_ms	ms;
	char	*input;

	(void)argc;
	(void)argv;
	init_ms(&ms, envp_raw);
	init_shlvl(&ms);
	rl_catch_signals = 0;
	sig_start(SIGINT, sigint_prompt);
	sig_start(SIGQUIT, sigquit_ignore);
	input = rl_or_gnl();
	clean_from_gnl(input);
	while (input)
	{
		if (*input && isatty(STDIN_FILENO))
			add_history(input);
		input = start_shell(&ms, input);
	}
	if (isatty(STDIN_FILENO) && !ms.e_b)
		write(1, "exit\n", 5);
	return (cleanup_readline(), free_all(&ms.mlc), ms.e_c);
}
