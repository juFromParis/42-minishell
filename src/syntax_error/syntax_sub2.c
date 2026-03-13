/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_sub2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 10:02:07 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/26 19:09:06 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"
#include "../utils/utils.h"
#include "syntax_error.h"

static int	check_token_error(char **array, char **array_str, int i)
{
	if (!array || !array[i])
		return (0);
	if (!ft_strcmp(array[i], "c") && array[i + 1] && ft_strcmp(array[i + 1],
			"o") && ft_strcmp(array[i + 1], "e") && ft_strcmp(array[i + 1],
			")"))
		return (return_error(array[i + 1], NULL), 1);
	if (!ft_strcmp(array[i], ")") && array[i + 1] && !ft_strcmp(array[i + 1],
			"c") && (!array_str || !array_str[i + 1]
			|| !is_redir_prefix(array_str[i + 1])))
		return (return_error(array_str[i + 1], NULL), 1);
	if (!ft_strcmp(array[i], ")") && array[i + 1] && !ft_strcmp(array[i + 1],
			"("))
		return (return_error(array[i + 1], NULL), 1);
	if (!ft_strcmp(array[i], "(") && array[i + 1] && !ft_strcmp(array[i + 1],
			")"))
		return (return_error(array[i + 1], NULL), 1);
	return (0);
}

int	is_error_between_ope(char **array, char **array_str)
{
	int	i;
	int	open;

	if (!array || !array[0])
		return (0);
	if (!ft_strcmp(array[0], ")"))
		return (return_error(")", NULL), 1);
	i = 0;
	open = 0;
	while (array[i])
	{
		if (check_token_error(array, array_str, i))
			return (1);
		if (!ft_strcmp(array[i], "("))
			open++;
		else if (!ft_strcmp(array[i], ")"))
		{
			if (open-- == 0)
				return (return_error(")", NULL), 1);
		}
		i++;
	}
	if (open > 0)
		return (return_error("(", NULL), 1);
	return (0);
}

int	is_error_sub(t_token *node)
{
	char	**array;
	char	**array_str;
	t_token	*tmp;
	int		i;

	if (!node)
		return (0);
	tmp = node;
	i = 0;
	while (tmp)
	{
		i++;
		tmp = tmp->next;
	}
	array = gen_sub_array(node, i);
	array_str = gen_sub_array_str(node, i);
	if (!array || !array_str)
		return (free_array(array), free_array(array_str), 0);
	if (is_error_between_ope(array, array_str))
		return (free_array(array), free_array(array_str), 1);
	return (free_array(array), free_array(array_str), 0);
}
