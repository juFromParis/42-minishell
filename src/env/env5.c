/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env5.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 19:34:22 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/27 16:13:02 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"
#include "env.h"

static t_env	**env_list_array(t_env *env_list, int *count)
{
	t_env	**arr;
	t_env	*cur;
	int		i;

	*count = 0;
	cur = env_list;
	while (cur && ++(*count))
		cur = cur->next;
	arr = malloc(sizeof(t_env *) * (*count));
	if (!arr)
		return (NULL);
	cur = env_list;
	i = 0;
	while (cur)
	{
		arr[i++] = cur;
		cur = cur->next;
	}
	return (arr);
}

static void	print_export_entry(t_env *entry)
{
	write(1, "export ", 7);
	ft_putstr_fd(entry->variable, 1);
	if (entry->value)
	{
		write(1, "=\"", 2);
		ft_putstr_fd(entry->value, 1);
		write(1, "\"\n", 2);
	}
	else
		write(1, "\n", 1);
}

void	print_export_list(t_env *env_list)
{
	t_env	**arr;
	int		count;
	int		i;

	if (!env_list)
		return ;
	arr = env_list_array(env_list, &count);
	if (!arr)
		return ;
	sort_env_list(arr, count);
	i = 0;
	while (i < count)
	{
		print_export_entry(arr[i]);
		i++;
	}
	free(arr);
}
