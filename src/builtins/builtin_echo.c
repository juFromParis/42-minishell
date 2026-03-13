/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:09:58 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/03 18:19:42 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "builtins.h"

int	is_all_n_option(char *arg)
{
	int	i;

	if (arg[0] != '-' || arg[1] != 'n')
		return (0);
	i = 1;
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

static void	builtin_echo_init(t_node *node, int *i, int *j, int *op_n)
{
	*i = 1;
	*j = 0;
	*op_n = 0;
	if (node->cmd[1] && is_all_n_option(node->cmd[1]) > 0)
	{
		*op_n = 1;
		(*j)++;
	}
}

static int	builtin_echo_skip_opt(t_node *node, int *i, int op_n, int *opt_flag)
{
	if (ft_strncmp(node->cmd[*i], "-n", 2) == 0 && op_n == 1 && *opt_flag == 0)
	{
		if (is_all_n_option(node->cmd[*i]) > 0)
		{
			(*i)++;
			return (1);
		}
		*opt_flag = 1;
	}
	else
		*opt_flag = 1;
	return (0);
}

int	builtin_echo(t_ms *ms, t_node *node)
{
	int	i;
	int	j;
	int	op_n;
	int	opt_flag;

	if (!node || !node->cmd)
		return (1);
	opt_flag = 0;
	builtin_echo_init(node, &i, &j, &op_n);
	while (node->cmd[i])
	{
		if (builtin_echo_skip_opt(node, &i, op_n, &opt_flag))
			continue ;
		j++;
		if ((op_n == 0 && i > 1) || (op_n == 1 && j > 2))
			ft_putstr_fd(" ", 1);
		ft_putstr_fd(node->cmd[i++], 1);
	}
	if (!op_n)
		ft_putstr_fd("\n", 1);
	ms->e_c = 0;
	return (0);
}
