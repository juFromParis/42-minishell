/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 11:01:31 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/26 19:09:06 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h"

int	is_error_cmd(t_token *token)
{
	if (!token)
		return (0);
	if (is_error_redir(token->value))
		return (1);
	if (is_error_quote(token->value))
		return (1);
	return (0);
}
