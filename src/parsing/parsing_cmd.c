/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 13:48:56 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 19:13:01 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static int	handle_redirection(t_ms *ms, t_node *node, char **array, int *i)
{
	char	*clean;
	int		quote;
	t_redir	*redir;

	if (!ms || !node || !array || !i)
		return (1);
	if (!array[*i + 1])
		return (1);
	quote = check_quotes2(array[*i + 1]);
	clean = remove_grouping_quotes(ms, array[*i + 1]);
	if (!clean)
		return (1);
	redir = redir_new(ms, array[*i], clean);
	if (!redir)
		return (1);
	redir_add_back(&node->redirs, redir);
	redir->quote = quote;
	*i += 2;
	return (0);
}

static void	handle_argument(t_ms *ms, t_node *node, char *word)
{
	char	*dup;
	int		q_type;
	char	**new_cmd;
	int		*new_cmd_q;

	if (!ms || !node || !word)
		return ;
	dup = ft_strdup_m(ms, word);
	if (!dup)
		return ;
	q_type = quote_type(word);
	new_cmd = add_arg(ms, node->cmd, ft_arrlen(node->cmd), dup);
	if (!new_cmd)
		return ;
	node->cmd = new_cmd;
	new_cmd_q = add_int(ms, node->cmd_q, ft_arrlen_int(node->cmd_q), q_type);
	if (!new_cmd_q)
		return ;
	node->cmd_q = new_cmd_q;
}

static int	parse_cmd_array(t_ms *ms, t_node *node, char **array)
{
	int	i;

	if (!ms || !node || !array)
		return (0);
	i = 0;
	while (array[i])
	{
		if (!ft_strcmp(array[i], "<") || !ft_strcmp(array[i], ">")
			|| !ft_strcmp(array[i], ">>") || !ft_strcmp(array[i], "<<"))
		{
			if (handle_redirection(ms, node, array, &i))
				return (0);
			continue ;
		}
		handle_argument(ms, node, array[i]);
		i++;
	}
	return (1);
}

int	parse_cmd_value_into_node(t_ms *ms, t_node *node, char *value)
{
	char	**array;

	if (!ms || !node || !value)
		return (0);
	array = split_for_redir(ms, value);
	if (!array)
		return (0);
	if (!parse_cmd_array(ms, node, array))
		return (0);
	return (1);
}

t_node	*parse_cmd(t_ms *ms, t_token **cur)
{
	t_node	*node;
	char	**array;

	if (!ms || !cur || !*cur || !is_cmd_token((*cur)->type))
		return (NULL);
	array = split_for_redir(ms, (*cur)->value);
	if (!array)
		return (NULL);
	node = new_node(ms, N_CMD, NULL, NULL);
	if (!node)
		return (NULL);
	node->cmd = NULL;
	node->cmd_q = NULL;
	node->file = NULL;
	node->redirs = NULL;
	if (!parse_cmd_array(ms, node, array))
		return (NULL);
	*cur = (*cur)->next;
	return (node);
}
