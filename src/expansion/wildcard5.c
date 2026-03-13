/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard5.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 13:59:25 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/19 14:12:37 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "expansion.h"

t_quote_state	update_quote_state(t_quote_state state, char c)
{
	if (c == '\'' && state != IN_DQUOTE)
	{
		if (state == IN_SQUOTE)
			return (NONE);
		else
			return (IN_SQUOTE);
	}
	else if (c == '\"' && state != IN_SQUOTE)
	{
		if (state == IN_DQUOTE)
			return (NONE);
		else
			return (IN_DQUOTE);
	}
	return (state);
}
