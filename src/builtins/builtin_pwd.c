/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:04:27 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/12 09:58:34 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../env/env.h"
#include "../inc/minishell.h"
#include "builtins.h"
#include <stdlib.h>
#include <unistd.h>

void	pwd_helper(void)
{
	ft_putstr_fd(EP "pwd: error retrieving current directory: ", 2);
	ft_putstr_fd("getcwd: cannot access parent directories: ", 2);
	ft_putendl_fd("No such file or directory", 2);
}

int	builtin_pwd(t_ms *ms)
{
	char	*pwd;
	char	*allocated_pwd;

	allocated_pwd = NULL;
	pwd = get_env_value(ms->env, "PWD");
	if (!pwd || access(pwd, F_OK) == -1)
	{
		allocated_pwd = getcwd(NULL, 0);
		pwd = allocated_pwd;
	}
	if (pwd && access(pwd, F_OK) != -1)
	{
		ft_putendl_fd(pwd, 1);
		ms->e_c = 0;
	}
	else
	{
		pwd_helper();
		ms->e_c = 1;
	}
	free(allocated_pwd);
	return (ms->e_c);
}
