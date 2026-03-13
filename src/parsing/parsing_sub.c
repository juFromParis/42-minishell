/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_sub.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 13:09:38 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 19:04:26 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	is_redir_prefix(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i] && ft_isspace(str[i]))
		i++;
	if (str[i] == '<' || str[i] == '>')
		return (1);
	return (0);
}

int	add_redir_sub(t_ms *ms, t_node *node, t_token **cur)
{
	t_node	tmp;

	if (!ms || !node || !cur || !*cur)
		return (1);
	ft_bzero(&tmp, sizeof(tmp));
	tmp.redirs = NULL;
	tmp.cmd = NULL;
	tmp.cmd_q = NULL;
	if (!parse_cmd_value_into_node(ms, &tmp, (*cur)->value))
		return (0);
	if (tmp.redirs)
	{
		if (!node->redirs)
			node->redirs = tmp.redirs;
		else
			redir_add_back(&node->redirs, tmp.redirs);
		tmp.redirs = NULL;
	}
	*cur = (*cur)->next;
	return (1);
}
