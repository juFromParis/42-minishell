/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:49:29 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 18:51:34 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	attach_parent_redirs(t_ms *ms, t_node *node, t_token **cur)
{
	while (*cur && (*cur)->type == T_CMD && is_redir_prefix((*cur)->value))
	{
		if (!add_redir_sub(ms, node, cur))
			return (0);
	}
	return (1);
}
