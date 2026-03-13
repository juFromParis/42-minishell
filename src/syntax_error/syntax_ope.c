/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_ope.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 13:30:37 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/27 15:19:29 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h" 

int	is_error_ope(t_token *token)
{
	t_token	*next;

	if (!token)
		return (0);
	if (ft_isoperator(token->type) && (token->prev == NULL
			|| token->next->type == T_END))
		return (return_error(token->value, NULL));
	if (ft_isoperator(token->type) && token->next == NULL)
		return (return_error("newline'", NULL));
	if (ft_isoperator(token->type) && ft_isoperator(token->next->type))
	{
		next = token->next;
		if ((token->type == T_OR && next->type == T_OR)
			|| (token->type == T_AND && next->type == T_AND))
			return (0);
		return (return_error(next->value, NULL));
	}
	return (0);
}
