/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 11:19:10 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/13 13:21:09 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "builtins.h"

static int	builtin_unset_error(t_ms *ms, char *arg)
{
	if (arg[0] == '-' && arg[1])
	{
		ft_putstr_fd(EP "unset: -", 2);
		ft_putchar_fd(arg[1], 2);
		ft_putendl_fd(EP "unset: invalid option", 2);
		ms->e_c = 2;
		return (1);
	}
	return (0);
}

static void	builtin_unset_var(t_ms *ms, char *name)
{
	t_env	**cur;
	t_env	*tmp;

	if (!ms || !ms->env || !name)
		return ;
	cur = &ms->env;
	while (*cur)
	{
		if ((*cur)->variable && ft_strcmp((*cur)->variable, name) == 0)
		{
			tmp = *cur;
			*cur = tmp->next;
			break ;
		}
		cur = &((*cur)->next);
	}
}

int	builtin_unset(t_ms *ms, t_node *node)
{
	int	i;

	if (!ms || !node || !node->cmd)
		return (1);
	if (!node->cmd[1])
	{
		ms->e_c = 0;
		return (ms->e_c);
	}
	i = 1;
	while (node->cmd[i])
	{
		if (builtin_unset_error(ms, node->cmd[i]))
			return (ms->e_c);
		builtin_unset_var(ms, node->cmd[i]);
		i++;
	}
	ms->e_c = 0;
	return (ms->e_c);
}
