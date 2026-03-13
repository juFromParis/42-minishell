/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_redirs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:17:57 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/03 16:54:10 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "expansion.h"

static void	expand_redirs_no_hd(t_ms *ms, t_redir *redir)
{
	char	*old;
	char	*expanded;

	old = redir->file;
	if (old && quote_type(old) == 0)
	{
		expanded = expand_and_unquote(ms, old, 0);
		redir->file = expanded;
	}
}

void	expand_redirs(t_ms *ms, t_redir *redir)
{
	char	*expanded;
	char	*old;

	if (!ms || !redir)
		return ;
	while (redir)
	{
		if (ft_strcmp(redir->type, "<<") != 0)
			expand_redirs_no_hd(ms, redir);
		else
		{
			old = redir->content;
			if (old && redir->quote == 0)
			{
				expanded = expand_and_unquote(ms, old, 0);
				redir->content = expanded;
			}
		}
		redir = redir->next;
	}
}
