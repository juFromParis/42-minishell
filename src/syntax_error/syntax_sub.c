/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_sub.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 10:02:07 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/27 15:20:56 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"
#include "../utils/utils.h"
#include "syntax_error.h"

static void	free_array_n(char **arr, int n)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (i < n)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

char	**gen_sub_array_str(t_token *node, int count)
{
	char	**array;
	int		i;

	i = 0;
	array = malloc(sizeof(char *) * (count + 1));
	if (!array)
		return (NULL);
	while (node)
	{
		if (node->value)
			array[i] = ft_strdup(node->value);
		else
			array[i] = ft_strdup("");
		if (!array[i])
			return (free_array_n(array, i), NULL);
		i++;
		node = node->next;
	}
	array[i] = NULL;
	return (array);
}

static char	*get_token_str(t_token *node)
{
	if (node->type == T_PARENT_OPEN || node->type == T_PARENT_CLOSE)
		return (node->value);
	else if (node->type == T_PIPE || node->type == T_OR || node->type == T_AND
		|| node->type == T_CB)
		return ("o");
	else if (node->type == T_END)
		return ("e");
	return ("c");
}

char	**gen_sub_array(t_token *node, int count)
{
	char	**array;
	int		i;

	i = 0;
	array = malloc(sizeof(char *) * (count + 1));
	if (!array)
		return (NULL);
	while (node)
	{
		array[i] = ft_strdup(get_token_str(node));
		if (!array[i])
			return (free_array_n(array, i), NULL);
		i++;
		node = node->next;
	}
	array[i] = NULL;
	return (array);
}
