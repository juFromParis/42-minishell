/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_expansion.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 09:59:22 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/06 14:03:56 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"

static void	delete_arg_inplace(char **args, int i)
{
	int	len;
	int	j;

	if (!args || i < 0)
		return ;
	len = ft_arrlen(args);
	if (i >= len)
		return ;
	free(args[i]);
	j = i;
	while (j < len)
	{
		args[j] = args[j + 1];
		j++;
	}
}

static void	clean_expansion_node(char **args, int *args_q, t_env *envp)
{
	char	*var;
	int		i;
	int		j;

	(void)envp;
	i = 0;
	if (!args || !args[0])
		return ;
	while (args[i])
	{
		j = 0;
		while (args[i][j] && args[i][j] != '$')
			j++;
		if (args[i][j] == '$' && (args[i][j + 1] != '?' && args[i][j
				+ 1] != '\0'))
		{
			var = args[i] + j + 1;
			if (!get_env_value(envp, var) && args_q[i] != 1)
				delete_arg_inplace(args, i);
		}
		i++;
	}
}

void	clean_expansion(t_node *node, t_env *envp)
{
	if (!node)
		return ;
	clean_expansion_node(node->cmd, node->cmd_q, envp);
	clean_expansion(node->left, envp);
	clean_expansion(node->right, envp);
}
