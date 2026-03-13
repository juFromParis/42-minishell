/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 11:22:55 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/11 14:37:19 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "./env/env.h"
#include "./exec/exec.h"
#include "./expansion/expansion.h"
#include <readline/readline.h>
#include <unistd.h>

void	clean_from_gnl(char *s)
{
	size_t	len;

	if (!s)
		return ;
	len = ft_strlen(s);
	if (len > 0 && s[len - 1] == '\n')
		s[len - 1] = '\0';
}

char	*rl_or_gnl(void)
{
	char	*prompt;
	char	*line;

	if (!isatty(STDIN_FILENO))
	{
		line = get_next_line(STDIN_FILENO);
		clean_from_gnl(line);
		return (line);
	}
	disable_echoctl();
	prompt = NULL;
	if (!prompt)
		return (readline(PROMPT));
	line = readline(prompt);
	free(prompt);
	return (line);
}

void	init_shlvl(t_ms *ms)
{
	char	*old_shlvl;

	if (!ms || !ms->env)
		return ;
	old_shlvl = ft_itoa_m(ms, ft_atoi(get_env_value(ms->env, "SHLVL")) + 1);
	if (!old_shlvl)
		return ;
	set_env(ms, "SHLVL", old_shlvl);
}

void	init_ms(t_ms *ms, char **envp_raw)
{
	ms->mlc = NULL;
	ms->ast = NULL;
	ms->e_b = 0;
	ms->e_c = 0;
	ms->env = NULL;
	ms->env = parse_env(ms, envp_raw);
	if (!ms->env)
		return ;
}
