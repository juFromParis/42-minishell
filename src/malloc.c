/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 11:44:50 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/10 16:39:05 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "env/env.h"

static void	*ft_malloc_init(t_mtype type, size_t nb)
{
	void	*ptr;

	ptr = NULL;
	if (type == T_CHAR)
		ptr = malloc(sizeof(char) * nb);
	else if (type == T_CHAR_TAB)
		ptr = malloc(sizeof(char *) * nb);
	else if (type == T_INT)
		ptr = malloc(sizeof(int) * nb);
	else if (type == T_INT_TAB)
		ptr = malloc(sizeof(int *) * nb);
	else if (type == T_MAIN)
		ptr = malloc(sizeof(t_ms) * nb);
	else if (type == T_ENV)
		ptr = malloc(sizeof(t_env) * nb);
	else if (type == T_TOKEN)
		ptr = malloc(sizeof(t_token) * nb);
	else if (type == T_NODE)
		ptr = malloc(sizeof(t_node) * nb);
	else if (type == T_REDIR)
		ptr = malloc(sizeof(t_redir) * nb);
	else if (type == T_SPLIT)
		ptr = malloc(sizeof(t_split) * nb);
	return (ptr);
}

void	*ft_malloc(t_malloc **list, t_mtype type, size_t nb)
{
	t_malloc	*new_node;
	void		*ptr;

	ptr = ft_malloc_init(type, nb);
	if (!ptr)
		return (NULL);
	new_node = malloc(sizeof(t_malloc));
	if (!new_node)
		return (free(ptr), NULL);
	new_node->address = ptr;
	new_node->next = *list;
	*list = new_node;
	return (ptr);
}

void	free_all(t_malloc **list)
{
	t_malloc	*tmp;

	while (*list)
	{
		tmp = *list;
		*list = (*list)->next;
		if (tmp->address)
		{
			free(tmp->address);
			tmp->address = NULL;
		}
		free(tmp);
	}
}
