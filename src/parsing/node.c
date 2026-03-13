/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 16:47:28 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 19:03:03 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_node	*new_node(t_ms *ms, t_node_type type, t_node *left, t_node *right)
{
	t_node	*node;

	if (!ms)
		return (NULL);
	node = ft_malloc(&ms->mlc_tmp, T_NODE, 1);
	if (!node)
		return (NULL);
	node->type = type;
	node->parent = NULL;
	node->left = left;
	node->right = right;
	node->redirs = NULL;
	node->file = NULL;
	node->cmd = NULL;
	node->cmd_q = NULL;
	return (node);
}
