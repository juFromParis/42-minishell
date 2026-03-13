/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 14:26:20 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 20:16:37 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static t_redir	*redir_init(t_ms *ms, char *type)
{
	t_redir	*redir;

	if (!ms)
		return (NULL);
	redir = ft_malloc(&ms->mlc_tmp, T_REDIR, 1);
	if (!redir)
		return (NULL);
	redir->type = NULL;
	redir->file = NULL;
	redir->delimiter = NULL;
	redir->content = NULL;
	redir->next = NULL;
	if (type)
	{
		redir->type = ft_strdup_m(ms, type);
		if (!redir->type)
			return (NULL);
	}
	return (redir);
}

t_redir	*redir_new(t_ms *ms, char *type, char *arg)
{
	t_redir	*redir;

	redir = redir_init(ms, type);
	if (!redir)
		return (NULL);
	if (type && !ft_strcmp(type, "<<"))
	{
		if (arg)
		{
			redir->delimiter = ft_strdup_m(ms, arg);
			if (!redir->delimiter)
				return (NULL);
		}
	}
	else
	{
		if (arg)
		{
			redir->file = ft_strdup_m(ms, arg);
			if (!redir->file)
				return (NULL);
		}
	}
	return (redir);
}

void	redir_add_back(t_redir **list, t_redir *new)
{
	t_redir	*tmp;

	if (!new)
		return ;
	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}
