/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_expansion2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 17:47:26 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/10 15:49:20 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../expansion/expansion.h"
#include "../parsing/parsing.h"

void	resize_cmd_q_after_split(t_ms *ms, t_node *node, int cmd_len)
{
	int	*new_q;
	int	old_q_len;
	int	k;

	if (!ms || !node || !node->cmd_q)
		return ;
	new_q = ft_malloc(&ms->mlc_tmp, T_INT, cmd_len + 1);
	if (!new_q)
		return ;
	old_q_len = get_cmd_q_len(node->cmd_q);
	k = 0;
	while (k < old_q_len && k < cmd_len)
	{
		new_q[k] = node->cmd_q[k];
		k++;
	}
	while (k < cmd_len)
	{
		new_q[k] = 0;
		k++;
	}
	new_q[cmd_len] = -1;
	node->cmd_q = new_q;
}

int	split_expanded_arg(t_ms *ms, t_node *node, int i, int *added)
{
	char	**split_space;
	int		n;
	int		cmd_len;

	if (!ms || !node || !added)
		return (1);
	*added = 0;
	split_space = ft_split_m(ms, node->cmd[i], ' ');
	if (!split_space)
		return (1);
	if (split_space[0] && split_space[1])
	{
		n = ft_arrlen(split_space);
		node->cmd = insert_wild_exp(ms, node->cmd, i, split_space);
		cmd_len = ft_arrlen(node->cmd);
		resize_cmd_q_after_split(ms, node, cmd_len);
		*added = n - 1;
	}
	return (0);
}

void	copy_kept_args(t_node *node, int cmd_q_len)
{
	int	i;
	int	j;

	if (!node || !node->cmd)
		return ;
	i = 0;
	j = 0;
	while (node->cmd[i])
	{
		if (should_keep_arg(node, i, cmd_q_len))
		{
			node->cmd[j] = node->cmd[i];
			if (node->cmd_q && i < cmd_q_len)
				node->cmd_q[j] = node->cmd_q[i];
			j++;
		}
		i++;
	}
	node->cmd[j] = NULL;
	if (node->cmd_q && j < cmd_q_len)
		node->cmd_q[j] = -1;
}
