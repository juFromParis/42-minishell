/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_expansion3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 17:51:11 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/25 17:51:44 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../builtins/builtins.h"
#include "../env/env.h"
#include "../expansion/expansion.h"
#include "../parsing/parsing.h"

int	get_cmd_q_len(int *cmd_q)
{
	int	len;

	len = 0;
	if (!cmd_q)
		return (0);
	while (cmd_q[len] != -1)
		len++;
	return (len);
}

int	should_keep_arg(t_node *node, int i, int cmd_q_len)
{
	if (node->cmd[i][0] != '\0')
		return (1);
	if (node->cmd_q && i < cmd_q_len && node->cmd_q[i] != 0)
		return (1);
	return (0);
}

void	keep_first_arg_only(t_node *node)
{
	int	i;

	i = 1;
	while (node->cmd[i])
	{
		free(node->cmd[i]);
		i++;
	}
	if (node->cmd[0])
		node->cmd[1] = NULL;
	if (node->cmd_q)
	{
		node->cmd_q[0] = 0;
		node->cmd_q[1] = -1;
	}
}
