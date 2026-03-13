/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_ast2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:55:43 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/11 12:25:34 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "../utils/utils.h"
#include "exec.h"
#include <fcntl.h>

int	execute_and_node(t_ms *ms, t_node *node)
{
	int	exit_code;

	if (!ms || !node || !ms->env)
	{
		perror("Invalid arguments to execute_and_node");
		if (ms)
			ms->e_c = 1;
		return (-1);
	}
	exit_code = execute_ast(ms, node->left);
	if (exit_code == 130)
		return (ms->e_c = 130, 130);
	if (exit_code == 0)
		exit_code = execute_ast(ms, node->right);
	if (exit_code != 7)
		ms->e_c = exit_code;
	return (exit_code);
}

int	execute_or_node(t_ms *ms, t_node *node)
{
	int	exit_code;

	if (!ms || !node || !ms->env)
	{
		perror("Invalid arguments to execute_or_node");
		if (ms)
			ms->e_c = 1;
		return (-1);
	}
	exit_code = execute_ast(ms, node->left);
	if (exit_code == 130)
		return (ms->e_c = 130, 130);
	if (exit_code != 0)
		exit_code = execute_ast(ms, node->right);
	if (exit_code != 7)
		ms->e_c = exit_code;
	return (exit_code);
}

int	path_check(char *pathname)
{
	if (!pathname)
		return (-1);
	if (access(pathname, X_OK) != 0)
		return (0);
	if (is_dir(pathname))
		return (0);
	return (1);
}
