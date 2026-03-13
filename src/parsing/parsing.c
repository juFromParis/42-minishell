/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 15:26:48 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 14:21:57 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

t_node	*parse_sub(t_ms *ms, t_token **cur)
{
	t_node	*sub;

	sub = parse_logical(ms, cur);
	if (*cur && (*cur)->type == T_PARENT_CLOSE)
		*cur = (*cur)->next;
	else
		return (NULL);
	return (sub);
}

t_node	*parse_parent(t_ms *ms, t_token **cur)
{
	t_node	*node;
	t_node	*cmd;

	if (!*cur)
		return (NULL);
	if ((*cur)->type == T_PARENT_OPEN)
	{
		*cur = (*cur)->next;
		node = parse_sub(ms, cur);
		if (!node)
			return (NULL);
		if (!attach_parent_redirs(ms, node, cur))
			return (NULL);
		return (node);
	}
	cmd = parse_cmd(ms, cur);
	if (!cmd)
		return (NULL);
	if (!attach_parent_redirs(ms, cmd, cur))
		return (NULL);
	return (cmd);
}

t_node	*parse_pipe(t_ms *ms, t_token **cur)
{
	t_node	*left;
	t_node	*right;
	t_node	*tmp;

	left = parse_parent(ms, cur);
	if (!left)
		return (NULL);
	while (*cur && (*cur)->type == T_PIPE)
	{
		*cur = (*cur)->next;
		right = parse_parent(ms, cur);
		if (!right)
			return (NULL);
		tmp = new_node(ms, N_PIPE, left, right);
		if (!tmp)
			return (NULL);
		left = tmp;
	}
	return (left);
}

t_node	*parse_logical(t_ms *ms, t_token **cur)
{
	t_node		*left;
	t_node		*right;
	t_node		*tmp;
	t_node_type	type;

	left = parse_pipe(ms, cur);
	if (!left)
		return (NULL);
	while (*cur && ((*cur)->type == T_AND || (*cur)->type == T_OR))
	{
		if ((*cur)->type == T_AND)
			type = N_AND;
		else
			type = N_OR;
		*cur = (*cur)->next;
		right = parse_pipe(ms, cur);
		if (!right)
			return (NULL);
		tmp = new_node(ms, type, left, right);
		if (!tmp)
			return (NULL);
		left = tmp;
	}
	return (left);
}

t_node	*parse(t_ms *ms, t_token *cur)
{
	if (!cur)
		return (NULL);
	return (parse_logical(ms, &cur));
}
