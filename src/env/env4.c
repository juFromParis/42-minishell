/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env4.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 16:34:06 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/27 16:09:38 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"
#include "env.h"

void	print_env_list(t_env *env_list)
{
	t_env	*current;

	current = env_list;
	if (!env_list)
		return ;
	while (current)
	{
		if (current->value)
		{
			ft_putstr_fd(current->variable, 1);
			write(1, "=", 1);
			ft_putstr_fd(current->value, 1);
			write(1, "\n", 1);
		}
		current = current->next;
	}
}

void	print_env(char *envp[])
{
	int	i;

	i = 0;
	while (envp[i])
	{
		ft_putstr_fd(envp[i], 1);
		write(1, "\n", 1);
		i++;
	}
}

static void	swap_env(t_env **a, t_env **b)
{
	t_env	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	sort_env_list(t_env **arr, int n)
{
	int	i;
	int	j;
	int	min;

	i = 0;
	while (i < n - 1)
	{
		min = i;
		j = i + 1;
		while (j < n)
		{
			if (ft_strcmp(arr[j]->variable, arr[min]->variable) < 0)
				min = j;
			j++;
		}
		if (min != i)
			swap_env(&arr[i], &arr[min]);
		i++;
	}
}
