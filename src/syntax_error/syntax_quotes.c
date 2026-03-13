/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 13:24:53 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/26 19:09:06 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h"

static int	is_error_dquote(char *str)
{
	int	in_d;
	int	in_s;
	int	i;

	if (!str)
		return (-1);
	in_d = 0;
	in_s = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == '\'' && in_d == 0)
			in_s = !in_s;
		else if (str[i] == '"' && in_s == 0)
			in_d = !in_d;
		i++;
	}
	return (in_d);
}

static int	is_error_squote(char *str)
{
	int	in_d;
	int	in_s;
	int	i;

	if (!str)
		return (-1);
	in_d = 0;
	in_s = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == '"' && in_s == 0)
			in_d = !in_d;
		else if (str[i] == '\'' && in_d == 0)
			in_s = !in_s;
		i++;
	}
	return (in_s);
}

int	is_error_quote(char *str)
{
	if (!str)
		return (1);
	if (is_error_dquote(str) == 1)
		return (return_error("\"", NULL));
	if (is_error_squote(str) == 1)
		return (return_error("'", NULL));
	return (0);
}
