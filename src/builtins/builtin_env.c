/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 15:09:42 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 17:11:20 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "builtins.h"

int	builtin_env(t_ms *ms)
{
	if (!ms || !ms->env)
		return (1);
	print_env_list(ms->env);
	ms->e_c = 0;
	return (ms->e_c);
}
