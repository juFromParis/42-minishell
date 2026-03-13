/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_expansion.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 15:28:48 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/03 18:03:33 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../expansion/expansion.h"
#include "../parsing/parsing.h"

static int	has_args_to_keep(t_node *node, int cmd_q_len)
{
	int	i;

	i = 0;
	while (node->cmd[i])
	{
		if (should_keep_arg(node, i, cmd_q_len))
			return (1);
		i++;
	}
	return (0);
}

void	delete_empty_args(t_node *node)
{
	int	cmd_q_len;

	if (!node || !node->cmd)
		return ;
	cmd_q_len = get_cmd_q_len(node->cmd_q);
	if (!has_args_to_keep(node, cmd_q_len))
	{
		keep_first_arg_only(node);
		return ;
	}
	copy_kept_args(node, cmd_q_len);
}

static int	expand_and_process_arg(t_ms *ms, t_node *node, int i)
{
	char	*old;
	int		n;
	int		cmd_q_len;

	old = node->cmd[i];
	node->cmd[i] = expand_and_unquote(ms, old, 1);
	if (!node->cmd[i])
		return (-1);
	cmd_q_len = get_cmd_q_len(node->cmd_q);
	if (node->cmd_q && i < cmd_q_len && node->cmd_q[i] == 0
		&& ft_strchr(node->cmd[i], ' '))
	{
		if (split_expanded_arg(ms, node, i, &n))
			return (1);
		return (n);
	}
	return (0);
}

static int	process_cmd_array(t_ms *ms, t_node *node)
{
	int	i;
	int	n;

	i = 0;
	while (node->cmd[i])
	{
		n = expand_and_process_arg(ms, node, i);
		if (n < 0)
			return (1);
		i += n + 1;
	}
	delete_empty_args(node);
	return (0);
}

int	expand_node(t_ms *ms, t_node *node)
{
	if (!ms || !node || !ms->env)
		return (1);
	if (node->cmd)
	{
		node->cmd = expand_array(ms, node->cmd);
		if (!node->cmd || process_cmd_array(ms, node))
			return (-1);
	}
	if (node->redirs)
		expand_redirs(ms, node->redirs);
	return (0);
}
