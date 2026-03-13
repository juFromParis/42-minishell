/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 09:46:29 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/27 11:31:59 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h"

int	return_error(char *str, char **array)
{
	char	*msg;
	char	*tmp;

	if (!str)
		return (0);
	tmp = ft_strjoin(EP SYNTAX_ERROR, str);
	if (!tmp)
	{
		if (array)
			free_array(array);
		return (1);
	}
	msg = ft_strjoin(tmp, "'");
	free(tmp);
	if (!msg)
	{
		if (array)
			free_array(array);
		return (1);
	}
	ft_putendl_fd(msg, 2);
	free(msg);
	if (array)
		free_array(array);
	return (1);
}

int	is_error_type(t_token *node)
{
	if (!node)
		return (0);
	if (ft_isoperator(node->type))
	{
		if (is_error_ope(node))
			return (1);
	}
	if (node->type == T_CMD)
	{
		if (is_error_cmd(node))
			return (1);
	}
	return (0);
}

int	is_error_nosub(t_token *node)
{
	if (!node)
		return (0);
	if (node->value)
		if (is_error_type(node))
			return (1);
	if (node->next)
		if (is_error_nosub(node->next))
			return (1);
	return (0);
}

int	is_syntax_error(t_token *node)
{
	if (!node)
		return (0);
	if (node->value)
	{
		if (is_error_sub(node))
			return (1);
		if (is_error_nosub(node))
			return (1);
	}
	return (0);
}
